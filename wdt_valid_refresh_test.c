#include "peripheral.h"

#define EXP_TIMEOUT_VALUE    20
#define EXP_REFRESH_ERROR    0

int main()
{
    uint32_t timeout_data;
    uint32_t count_before;
    uint32_t count_after;
    uint32_t status;
    uint32_t actual_refresh_error;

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

    // Read count before valid refresh
    count_before = mmio_read(WDT_BASE_ADDR +
                             WDT_COUNT_ADDR);

    // Valid refresh sequence
    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,
               WDT_REFRESH_KEY1);

    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,
               WDT_REFRESH_KEY2);

    // Read count after valid refresh
    count_after = mmio_read(WDT_BASE_ADDR +
                            WDT_COUNT_ADDR);

    // Valid refresh should reload the counter
    if (count_after > EXP_TIMEOUT_VALUE ||
        count_after == 0)
        error_print(1);
    else
        info_print(2);

    // Read status
    status = mmio_read(WDT_BASE_ADDR +
                       WDT_STATUS_ADDR);

    // Valid refresh should not generate refresh error
    actual_refresh_error = status &
                           WDT_STATUS_REFRESH_ERROR;

    if (actual_refresh_error != EXP_REFRESH_ERROR)
        error_print(2);
    else
        info_print(3);

    send_handshake_to_sv();
}
