#include "peripheral.h"

#define EXP_CTRL_CORE        (WDT_CTRL_ENABLE | \
                              WDT_CTRL_RESET_EN | \
                              WDT_SCOPE_CORE)

#define EXP_CTRL_CLUSTER     (WDT_CTRL_ENABLE | \
                              WDT_CTRL_RESET_EN | \
                              WDT_SCOPE_CLUSTER)

#define EXP_CTRL_SUBSYSTEM   (WDT_CTRL_ENABLE | \
                              WDT_CTRL_RESET_EN | \
                              WDT_SCOPE_SUBSYSTEM)

#define EXP_CTRL_SOC         (WDT_CTRL_ENABLE | \
                              WDT_CTRL_RESET_EN | \
                              WDT_SCOPE_SOC)

int main()
{
    uint32_t ctrl_reg;

    // Core
    mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,
               EXP_CTRL_CORE);

    ctrl_reg = mmio_read(WDT_BASE_ADDR +
                         WDT_CTRL_ADDR);

    // Self checking logic
    if (ctrl_reg != EXP_CTRL_CORE)
        error_print(0);
    else
        info_print(1);

    // Delay by repeated reads
    ctrl_reg = mmio_read(WDT_BASE_ADDR +
                         WDT_CTRL_ADDR);

    ctrl_reg = mmio_read(WDT_BASE_ADDR +
                         WDT_CTRL_ADDR);


    // Cluster
    mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,
               EXP_CTRL_CLUSTER);

    ctrl_reg = mmio_read(WDT_BASE_ADDR +
                         WDT_CTRL_ADDR);

    // Self checking logic
    if (ctrl_reg != EXP_CTRL_CLUSTER)
        error_print(1);
    else
        info_print(2);

    // Delay by repeated reads
    ctrl_reg = mmio_read(WDT_BASE_ADDR +
                         WDT_CTRL_ADDR);

    ctrl_reg = mmio_read(WDT_BASE_ADDR +
                         WDT_CTRL_ADDR);


    // Subsystem
    mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,
               EXP_CTRL_SUBSYSTEM);

    ctrl_reg = mmio_read(WDT_BASE_ADDR +
                         WDT_CTRL_ADDR);

    // Self checking logic
    if (ctrl_reg != EXP_CTRL_SUBSYSTEM)
        error_print(2);
    else
        info_print(3);

    // Delay by repeated reads
    ctrl_reg = mmio_read(WDT_BASE_ADDR +
                         WDT_CTRL_ADDR);

    ctrl_reg = mmio_read(WDT_BASE_ADDR +
                         WDT_CTRL_ADDR);


    // SoC
    mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,
               EXP_CTRL_SOC);

    ctrl_reg = mmio_read(WDT_BASE_ADDR +
                         WDT_CTRL_ADDR);

    // Self checking logic
    if (ctrl_reg != EXP_CTRL_SOC)
        error_print(3);
    else
        info_print(4);

    // Delay by repeated reads
    ctrl_reg = mmio_read(WDT_BASE_ADDR +
                         WDT_CTRL_ADDR);

    ctrl_reg = mmio_read(WDT_BASE_ADDR +
                         WDT_CTRL_ADDR);

    send_handshake_to_sv();
}
