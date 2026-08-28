#include "peripheral.h"

#define EXP_TIMEOUT_VALUE    10

int main()
{
    uint32_t timeout_data;
    uint32_t count1;
    uint32_t count2;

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

    // Enable WDT
    mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,
               WDT_CTRL_ENABLE |
               WDT_CTRL_RESET_EN);

    // Disable WDT
    mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR, 0);

    // Read count before valid refresh
    count1 = mmio_read(WDT_BASE_ADDR +
                       WDT_COUNT_ADDR);

    // Valid refresh sequence
    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,
               WDT_REFRESH_KEY1);

    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,
               WDT_REFRESH_KEY2);

    // Read count after valid refresh
    count2 = mmio_read(WDT_BASE_ADDR +
                       WDT_COUNT_ADDR);

    // Self checking logic
    if (count2 != count1)
        error_print(1);
    else
        info_print(2);

    send_handshake_to_sv();
}
