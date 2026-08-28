#include "peripheral.h"

#define EXP_TIMEOUT_VALUE    100

int main()
{
    uint32_t timeout_before;
    uint32_t timeout_after;

    // Program timeout
    mmio_write(WDT_BASE_ADDR + WDT_TIMEOUT_ADDR,
               EXP_TIMEOUT_VALUE);

    // Enable WDT
    mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,
               WDT_CTRL_ENABLE);

    // Read programmed timeout
    timeout_before = mmio_read(WDT_BASE_ADDR +
                               WDT_TIMEOUT_ADDR);

    // Self checking logic
    if (timeout_before != EXP_TIMEOUT_VALUE)
        error_print(0);
    else
        info_print(1);

    // Lock watchdog
    mmio_write(WDT_BASE_ADDR + WDT_LOCK_ADDR,
               WDT_LOCK_KEY);

    // Try to modify timeout
    mmio_write(WDT_BASE_ADDR + WDT_TIMEOUT_ADDR,
               200);

    // Read timeout again
    timeout_after = mmio_read(WDT_BASE_ADDR +
                              WDT_TIMEOUT_ADDR);

    // Self checking logic
    if (timeout_after != EXP_TIMEOUT_VALUE)
        error_print(1);
    else
        info_print(2);

    send_handshake_to_sv();
}
