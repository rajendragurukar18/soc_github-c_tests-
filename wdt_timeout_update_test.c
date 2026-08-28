#include "peripheral.h"

#define EXP_TIMEOUT_INITIAL    50
#define EXP_TIMEOUT_UPDATED    100

int main()
{
    uint32_t timeout_initial;
    uint32_t timeout_updated;
    uint32_t count1;
    uint32_t count2;

    // Program initial timeout
    mmio_write(WDT_BASE_ADDR + WDT_TIMEOUT_ADDR,
               EXP_TIMEOUT_INITIAL);

    // Read initial timeout
    timeout_initial = mmio_read(WDT_BASE_ADDR +
                                WDT_TIMEOUT_ADDR);

    // Self checking logic
    if (timeout_initial != EXP_TIMEOUT_INITIAL)
        error_print(0);
    else
        info_print(1);

    // Enable WDT
    mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,
               WDT_CTRL_ENABLE |
               WDT_CTRL_RESET_EN);

    // Read current count
    count1 = mmio_read(WDT_BASE_ADDR +
                       WDT_COUNT_ADDR);

    // Update timeout while WDT is running
    mmio_write(WDT_BASE_ADDR + WDT_TIMEOUT_ADDR,
               EXP_TIMEOUT_UPDATED);

    // Read updated timeout
    timeout_updated = mmio_read(WDT_BASE_ADDR +
                                WDT_TIMEOUT_ADDR);

    // Self checking logic
    if (timeout_updated != EXP_TIMEOUT_UPDATED)
        error_print(1);
    else
        info_print(2);

    // Read updated count
    count2 = mmio_read(WDT_BASE_ADDR +
                       WDT_COUNT_ADDR);

    // Self checking logic
    if (count2 > EXP_TIMEOUT_UPDATED)
        error_print(2);
    else
        info_print(3);

    send_handshake_to_sv();
}
