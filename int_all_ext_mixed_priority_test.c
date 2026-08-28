#include "peripheral.h"

/* ============================================================
 * Expected GPIO PINMUX values
 * ============================================================ */

#define EXP_GPIO_PINMUX0_VALUE     1509949444U
#define EXP_GPIO_PINMUX1_VALUE     585U


/* ============================================================
 * Expected IRQ10 values
 * Priority = 5
 * ============================================================ */

#define EXP_IRQ10_ENABLE_VALUE     0x00000001U
#define EXP_IRQ10_ATTR_VALUE       0x00000000U
#define EXP_IRQ10_CTL_VALUE        0x00000053U


/* ============================================================
 * Expected IRQ11 values
 * Priority = 5
 * ============================================================ */

#define EXP_IRQ11_ENABLE_VALUE     0x00000001U
#define EXP_IRQ11_ATTR_VALUE       0x00000000U
#define EXP_IRQ11_CTL_VALUE        0x00000053U


/* ============================================================
 * Expected IRQ12 values
 * Priority = 10
 * ============================================================ */

#define EXP_IRQ12_ENABLE_VALUE     0x00000001U
#define EXP_IRQ12_ATTR_VALUE       0x00000000U
#define EXP_IRQ12_CTL_VALUE        0x000000A3U


/* ============================================================
 * Expected IRQ13 values
 * Priority = 10
 * ============================================================ */

#define EXP_IRQ13_ENABLE_VALUE     0x00000001U
#define EXP_IRQ13_ATTR_VALUE       0x00000000U
#define EXP_IRQ13_CTL_VALUE        0x000000A3U


/* ============================================================
 * Expected IRQ14 values
 * Priority = 2
 * ============================================================ */

#define EXP_IRQ14_ENABLE_VALUE     0x00000001U
#define EXP_IRQ14_ATTR_VALUE       0x00000000U
#define EXP_IRQ14_CTL_VALUE        0x00000023U


/* ============================================================
 * Expected IRQ15 values
 * Priority = 2
 * ============================================================ */

#define EXP_IRQ15_ENABLE_VALUE     0x00000001U
#define EXP_IRQ15_ATTR_VALUE       0x00000000U
#define EXP_IRQ15_CTL_VALUE        0x00000023U


int main()
{
    uint32_t actual_data;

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
     * GPIO PINMUX0 Configuration
     * ============================================================ */

    mmio_write(
        GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR,
        EXP_GPIO_PINMUX0_VALUE
    );

    actual_data =
        mmio_read(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR);

    if (actual_data != EXP_GPIO_PINMUX0_VALUE)
        error_print(0);
    else
        info_print(1);


    /* ============================================================
     * GPIO PINMUX1 Configuration
     * ============================================================ */

    mmio_write(
        GPIO_BASE_ADDR + GPIO_PINMUX1_ADDR,
        EXP_GPIO_PINMUX1_VALUE
    );

    actual_data =
        mmio_read(GPIO_BASE_ADDR + GPIO_PINMUX1_ADDR);

    if (actual_data != EXP_GPIO_PINMUX1_VALUE)
        error_print(1);
    else
        info_print(2);


    /* ============================================================
     * IRQ10 Configuration
     * ============================================================ */

    /* Enable */

    mmio_write(
        IRQ10_ENABLE_REG_ADDR,
        EXP_IRQ10_ENABLE_VALUE
    );

    actual_data =
        mmio_read(IRQ10_ENABLE_REG_ADDR);

    if (actual_data != EXP_IRQ10_ENABLE_VALUE)
        error_print(2);
    else
        info_print(3);


    /* Attribute */

    mmio_write(
        IRQ10_ATTR_REG_ADDR,
        EXP_IRQ10_ATTR_VALUE
    );

    actual_data =
        mmio_read(IRQ10_ATTR_REG_ADDR);

    if (actual_data != EXP_IRQ10_ATTR_VALUE)
        error_print(3);
    else
        info_print(4);


    /* Control */

    mmio_write(
        IRQ10_CTL_REG_ADDR,
        EXP_IRQ10_CTL_VALUE
    );

    actual_data =
        mmio_read(IRQ10_CTL_REG_ADDR);

    if (actual_data != EXP_IRQ10_CTL_VALUE)
        error_print(4);
    else
        info_print(5);


    /* ============================================================
     * IRQ11 Configuration
     * ============================================================ */

    /* Enable */

    mmio_write(
        IRQ11_ENABLE_REG_ADDR,
        EXP_IRQ11_ENABLE_VALUE
    );

    actual_data =
        mmio_read(IRQ11_ENABLE_REG_ADDR);

    if (actual_data != EXP_IRQ11_ENABLE_VALUE)
        error_print(5);
    else
        info_print(6);


    /* Attribute */

    mmio_write(
        IRQ11_ATTR_REG_ADDR,
        EXP_IRQ11_ATTR_VALUE
    );

    actual_data =
        mmio_read(IRQ11_ATTR_REG_ADDR);

    if (actual_data != EXP_IRQ11_ATTR_VALUE)
        error_print(6);
    else
        info_print(7);


    /* Control */

    mmio_write(
        IRQ11_CTL_REG_ADDR,
        EXP_IRQ11_CTL_VALUE
    );

    actual_data =
        mmio_read(IRQ11_CTL_REG_ADDR);

    if (actual_data != EXP_IRQ11_CTL_VALUE)
        error_print(7);
    else
        info_print(8);


    /* ============================================================
     * IRQ12 Configuration
     * ============================================================ */

    /* Enable */

    mmio_write(
        IRQ12_ENABLE_REG_ADDR,
        EXP_IRQ12_ENABLE_VALUE
    );

    actual_data =
        mmio_read(IRQ12_ENABLE_REG_ADDR);

    if (actual_data != EXP_IRQ12_ENABLE_VALUE)
        error_print(8);
    else
        info_print(9);


    /* Attribute */

    mmio_write(
        IRQ12_ATTR_REG_ADDR,
        EXP_IRQ12_ATTR_VALUE
    );

    actual_data =
        mmio_read(IRQ12_ATTR_REG_ADDR);

    if (actual_data != EXP_IRQ12_ATTR_VALUE)
        error_print(9);
    else
        info_print(10);


    /* Control */

    mmio_write(
        IRQ12_CTL_REG_ADDR,
        EXP_IRQ12_CTL_VALUE
    );

    actual_data =
        mmio_read(IRQ12_CTL_REG_ADDR);

    if (actual_data != EXP_IRQ12_CTL_VALUE)
        error_print(10);
    else
        info_print(11);


    /* ============================================================
     * IRQ13 Configuration
     * ============================================================ */

    /* Enable */

    mmio_write(
        IRQ13_ENABLE_REG_ADDR,
        EXP_IRQ13_ENABLE_VALUE
    );

    actual_data =
        mmio_read(IRQ13_ENABLE_REG_ADDR);

    if (actual_data != EXP_IRQ13_ENABLE_VALUE)
        error_print(11);
    else
        info_print(12);


    /* Attribute */

    mmio_write(
        IRQ13_ATTR_REG_ADDR,
        EXP_IRQ13_ATTR_VALUE
    );

    actual_data =
        mmio_read(IRQ13_ATTR_REG_ADDR);

    if (actual_data != EXP_IRQ13_ATTR_VALUE)
        error_print(12);
    else
        info_print(13);


    /* Control */

    mmio_write(
        IRQ13_CTL_REG_ADDR,
        EXP_IRQ13_CTL_VALUE
    );

    actual_data =
        mmio_read(IRQ13_CTL_REG_ADDR);

    if (actual_data != EXP_IRQ13_CTL_VALUE)
        error_print(13);
    else
        info_print(14);


    /* ============================================================
     * IRQ14 Configuration
     * ============================================================ */

    /* Enable */

    mmio_write(
        IRQ14_ENABLE_REG_ADDR,
        EXP_IRQ14_ENABLE_VALUE
    );

    actual_data =
        mmio_read(IRQ14_ENABLE_REG_ADDR);

    if (actual_data != EXP_IRQ14_ENABLE_VALUE)
        error_print(14);
    else
        info_print(15);


    /* Attribute */

    mmio_write(
        IRQ14_ATTR_REG_ADDR,
        EXP_IRQ14_ATTR_VALUE
    );

    actual_data =
        mmio_read(IRQ14_ATTR_REG_ADDR);

    if (actual_data != EXP_IRQ14_ATTR_VALUE)
        error_print(15);
    else
        info_print(16);


    /* Control */

    mmio_write(
        IRQ14_CTL_REG_ADDR,
        EXP_IRQ14_CTL_VALUE
    );

    actual_data =
        mmio_read(IRQ14_CTL_REG_ADDR);

    if (actual_data != EXP_IRQ14_CTL_VALUE)
        error_print(16);
    else
        info_print(17);


    /* ============================================================
     * IRQ15 Configuration
     * ============================================================ */

    /* Enable */

    mmio_write(
        IRQ15_ENABLE_REG_ADDR,
        EXP_IRQ15_ENABLE_VALUE
    );

    actual_data =
        mmio_read(IRQ15_ENABLE_REG_ADDR);

    if (actual_data != EXP_IRQ15_ENABLE_VALUE)
        error_print(17);
    else
        info_print(18);


    /* Attribute */

    mmio_write(
        IRQ15_ATTR_REG_ADDR,
        EXP_IRQ15_ATTR_VALUE
    );

    actual_data =
        mmio_read(IRQ15_ATTR_REG_ADDR);

    if (actual_data != EXP_IRQ15_ATTR_VALUE)
        error_print(18);
    else
        info_print(19);


    /* Control */

    mmio_write(
        IRQ15_CTL_REG_ADDR,
        EXP_IRQ15_CTL_VALUE
    );

    actual_data =
        mmio_read(IRQ15_CTL_REG_ADDR);

    if (actual_data != EXP_IRQ15_CTL_VALUE)
        error_print(19);
    else
        info_print(20);


    /* ============================================================
     * All configuration register checks passed
     *
     * Inform SV/UVM that C-side configuration is complete.
     *
     * After this handshake, SV can drive the required GPIO
     * interrupt combinations for your priority test.
     * ============================================================ */

    info_print(0x2222);

    send_handshake_to_sv(1);


    /* ============================================================
     * Configuration Test Complete
     * ============================================================ */

    info_print(0x9000);

    return 0;
}
