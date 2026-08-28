#include "peripheral.h"

#define EXP_TIMEOUT_VALUE    20
#define EXP_WDT_DISABLE      0
#define EXP_WDT_ENABLE       WDT_CTRL_ENABLE | WDT_CTRL_RESET_EN

int main()
{
    uint32_t timeout_data;
    uint32_t count_enable;
    uint32_t count_disable;
    uint32_t count_reenable;

    // Program timeout
    mmio_write(WDT_BASE_ADDR + WDT_TIMEOUT_ADDR,
               EXP_TIMEOUT_VALUE);

    // Read timeout register
    timeout_data = mmio_read(WDT_BASE_ADDR +
                             WDT_TIMEOUT_ADDR);

    // Self checking logic
    if (timeout_data != EXP_TIMEOUT_VALUE)
        error_print(0);
    else
        info_print(1);

    // Enable watchdog
    mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,
               EXP_WDT_ENABLE);

    // Read count after enable
    count_enable = mmio_read(WDT_BASE_ADDR +
                             WDT_COUNT_ADDR);

    // Disable watchdog
    mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,
               EXP_WDT_DISABLE);

    // Read count after disable
    count_disable = mmio_read(WDT_BASE_ADDR +
                              WDT_COUNT_ADDR);

    // Self checking logic
    if (count_disable != count_enable)
        error_print(1);
    else
        info_print(2);

    // Enable watchdog again
    mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,
               EXP_WDT_ENABLE);

    // Read count after re-enable
    count_reenable = mmio_read(WDT_BASE_ADDR +
                               WDT_COUNT_ADDR);

    // Self checking logic
    if (count_reenable > EXP_TIMEOUT_VALUE)
        error_print(2);
    else
        info_print(3);

    // Enable watchdog again
    mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,
               EXP_WDT_ENABLE);

    send_handshake_to_sv();
}
