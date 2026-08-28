#include "peripheral.h"

#define EXP_TIMEOUT_VALUE    50
#define EXP_WDT_DISABLE      0

int main()
{
    uint32_t timeout_data;
    uint32_t count1;
    uint32_t count2;
    uint32_t count3;
    uint32_t count4;
    uint32_t ctrl_data;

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

    // Read count
    count1 = mmio_read(WDT_BASE_ADDR +
                       WDT_COUNT_ADDR);

    // Read status
    mmio_read(WDT_BASE_ADDR +
              WDT_STATUS_ADDR);

    // Read count again
    count2 = mmio_read(WDT_BASE_ADDR +
                       WDT_COUNT_ADDR);

    // Self checking logic
    if (count2 > count1)
        error_print(1);
    else
        info_print(2);

    // Disable WDT
    mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,
               EXP_WDT_DISABLE);

    // Read CTRL register
    ctrl_data = mmio_read(WDT_BASE_ADDR +
                          WDT_CTRL_ADDR);

    // Self checking logic
    if (ctrl_data != EXP_WDT_DISABLE)
        error_print(2);
    else
        info_print(3);

    // Read count after disable
    count3 = mmio_read(WDT_BASE_ADDR +
                       WDT_COUNT_ADDR);

    // Read status
    mmio_read(WDT_BASE_ADDR +
              WDT_STATUS_ADDR);

    // Read count again
    count4 = mmio_read(WDT_BASE_ADDR +
                       WDT_COUNT_ADDR);

    // Self checking logic
    if (count4 != count3)
        error_print(3);
    else
        info_print(4);

    send_handshake_to_sv();
}
