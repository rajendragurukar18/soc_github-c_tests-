#include "peripheral.h"

#define EXP_TIMEOUT_VALUE    20
#define EXP_REFRESH_ERROR    WDT_STATUS_REFRESH_ERROR

int main()
{
    uint32_t timeout_data;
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

    // Invalid refresh sequence
    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,
               0x12);

    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,
               0x34);

    // Read WDT status
    status = mmio_read(WDT_BASE_ADDR +
                       WDT_STATUS_ADDR);

    // Get actual refresh error flag
    actual_refresh_error = status &
                           WDT_STATUS_REFRESH_ERROR;

    // Self checking logic
    if (actual_refresh_error != EXP_REFRESH_ERROR)
        error_print(1);
    else
        info_print(2);

    send_handshake_to_sv();
}
