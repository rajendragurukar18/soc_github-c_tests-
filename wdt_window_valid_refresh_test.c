#include "peripheral.h"

#define EXP_TIMEOUT_VALUE       25
#define EXP_WINDOW_VALUE        10
#define EXP_WINDOW_VIOLATION    WDT_STATUS_WINDOW_VIOLATION

int main()
{
    uint32_t timeout_data;
    uint32_t window_data;
    uint32_t status;
    uint32_t actual_window_violation;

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

    // Program window value
    mmio_write(WDT_BASE_ADDR + WDT_WINDOW_ADDR,
               EXP_WINDOW_VALUE);

    // Read window register
    window_data = mmio_read(WDT_BASE_ADDR +
                            WDT_WINDOW_ADDR);

    // Self checking logic
    if (window_data != EXP_WINDOW_VALUE)
        error_print(1);
    else
        info_print(2);

    // Enable WDT with Window Mode and Reset
    mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,
               WDT_CTRL_ENABLE |
               WDT_CTRL_RESET_EN |
               WDT_CTRL_WINDOW_EN);

    // Valid refresh key sequence
    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,
               WDT_REFRESH_KEY1);

    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,
               WDT_REFRESH_KEY2);

    // Read status
    status = mmio_read(WDT_BASE_ADDR +
                       WDT_STATUS_ADDR);

    // Get actual window violation flag
    actual_window_violation = status &
                              WDT_STATUS_WINDOW_VIOLATION;

    // Self checking logic
    if (actual_window_violation != EXP_WINDOW_VIOLATION)
        error_print(2);
    else
        info_print(3);

    send_handshake_to_sv();
}
