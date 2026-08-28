#include "peripheral.h"

/* ============================================================
 * Expected values
 * ============================================================ */

#define EXP_IRQ10_ENABLE_VALUE     0x00000001
#define EXP_IRQ10_ATTR_VALUE       0x00000000
#define EXP_IRQ10_CTL_VALUE        0x000000D3

#define EXP_INT_ID                 IRQ10_ID

/* GPIO PINMUX expected values */

#define EXP_GPIO_PINMUX0_VALUE     150994944U
#define EXP_GPIO_PINMUX1_VALUE     585U


int main()
{
    uint32_t actual_irq10_enable;
    uint32_t actual_irq10_attr;
    uint32_t actual_irq10_ctl;

    uint32_t actual_pinmux0;
    uint32_t actual_pinmux1;

    uint32_t actual_int_info;
    uint32_t actual_irq_id;


    /* ============================================================
     * Test Start
     * ============================================================ */

    info_print(0x0000);


    /* ============================================================
     * Enable Global Machine Interrupt
     *
     * mstatus.MIE = bit[3]
     * ============================================================ */

    asm volatile (
        "li t0, 0x8\n"
        "csrrs x0, mstatus, t0\n"
    );


    /* ============================================================
     * Enable Machine External Interrupt
     * ============================================================ */

    asm volatile (
        "li t0, 0xFC000000\n"
        "csrrs x0, mie, t0\n"
    );


    /* ============================================================
     * GPIO PINMUX Configuration
     * ============================================================ */

    mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR,
               EXP_GPIO_PINMUX0_VALUE);

    mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX1_ADDR,
               EXP_GPIO_PINMUX1_VALUE);


    /* ============================================================
     * Read GPIO PINMUX0
     * ============================================================ */

    actual_pinmux0 =
        mmio_read(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR);


    /* Self checking logic */

    if (actual_pinmux0 != EXP_GPIO_PINMUX0_VALUE)
        error_print(0);
    else
        info_print(1);


    /* ============================================================
     * Read GPIO PINMUX1
     * ============================================================ */

    actual_pinmux1 =
        mmio_read(GPIO_BASE_ADDR + GPIO_PINMUX1_ADDR);


    /* Self checking logic */

    if (actual_pinmux1 != EXP_GPIO_PINMUX1_VALUE)
        error_print(1);
    else
        info_print(2);


    /* ============================================================
     * Enable IRQ10
     * ============================================================ */

    mmio_write(IRQ10_ENABLE_REG_ADDR,
               EXP_IRQ10_ENABLE_VALUE);

    for (int i = 0; i < 10000; i++);

    actual_irq10_enable =
        mmio_read(IRQ10_ENABLE_REG_ADDR);


    /* Self checking logic */

    if (actual_irq10_enable != EXP_IRQ10_ENABLE_VALUE)
        error_print(2);
    else
        info_print(3);


  
    /* ============================================================
     * Program IRQ10 Control
     * ============================================================ */

    mmio_write(IRQ10_CTL_REG_ADDR,
               EXP_IRQ10_CTL_VALUE);

    for (int i = 0; i < 10000; i++);

    actual_irq10_ctl =
        mmio_read(IRQ10_CTL_REG_ADDR);


    /* Self checking logic */

    if (actual_irq10_ctl != EXP_IRQ10_CTL_VALUE)
        error_print(4);
    else
        info_print(5);


    /* ============================================================
     * Configuration completed successfully
     *
     * Inform SV to generate GPIO interrupt corresponding to IRQ10.
     * ============================================================ */

    send_handshake_to_sv(1);


    /* ============================================================
     * Read Interrupt Controller Information
     *
     * SV should generate IRQ10 after the handshake.
     * ============================================================ */
    for (int i = 0; i < 5000; i++);

    actual_int_info =
        mmio_read(INT_INFO_REG);


    /* ============================================================
     * Extract Interrupt ID
     *
     * Current assumption:
     * IRQ ID is contained in bits [4:0].
     *
     * Change this mask if INT_INFO_REG has a different format.
     * ============================================================ */

    actual_irq_id =
        actual_int_info & 0x0000001FU;


    /* ============================================================
     * Self checking logic
     *
     * Actual IRQ ID must match IRQ10.
     * ============================================================ */

    if (actual_irq_id != EXP_INT_ID)
        error_print(5);
    else
        info_print(6);


    /* ============================================================
     * Test Complete
     * ============================================================ */

    info_print(0x900A);

}
