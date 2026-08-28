#include "peripheral.h"

#define EXP_RESET_WIDTH_VALUE    10
#define EXP_TIMEOUT_VALUE        5
#define EXP_TIMEOUT_FLAG         WDT_STATUS_TIMEOUT_FLAG

int main()
{
    uint32_t reset_width;
    uint32_t timeout_data;
    uint32_t status;
    uint32_t actual_timeout_flag;

    // Program reset pulse width
    mmio_write(WDT_BASE_ADDR + WDT_RESET_WIDTH_ADDR,
               EXP_RESET_WIDTH_VALUE);

    // Read back reset width
    reset_width = mmio_read(WDT_BASE_ADDR +
                            WDT_RESET_WIDTH_ADDR);

    // Self checking logic
    if (reset_width != EXP_RESET_WIDTH_VALUE)
        error_print(0);
    else
        info_print(1);

    // Program watchdog timeout
    mmio_write(WDT_BASE_ADDR + WDT_TIMEOUT_ADDR,
               EXP_TIMEOUT_VALUE);

    // Read back timeout value
    timeout_data = mmio_read(WDT_BASE_ADDR +
                             WDT_TIMEOUT_ADDR);

    // Self checking logic
    if (timeout_data != EXP_TIMEOUT_VALUE)
        error_print(1);
    else
        info_print(2);

    // Enable watchdog
    mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,
               WDT_CTRL_ENABLE |
               WDT_CTRL_RESET_EN);

    for (int i = 0; i < 10000; i++);
    

    // Get actual timeout flag
    actual_timeout_flag = status &
                          WDT_STATUS_TIMEOUT_FLAG;

    // Self checking logic
    if (actual_timeout_flag != EXP_TIMEOUT_FLAG)
        error_print(2);
    else
        info_print(3);

    send_handshake_to_sv();
}
