#include "peripheral.h"

#define EXP_TIMEOUT_VALUE    100

int main()
{
    uint32_t timeout_data;
    uint32_t count1;
    uint32_t count2;
    uint32_t count3;
    uint32_t count4;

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

    // Refresh 1
    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,
               WDT_REFRESH_KEY1);

    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,
               WDT_REFRESH_KEY2);

    count1 = mmio_read(WDT_BASE_ADDR +
                       WDT_COUNT_ADDR);

    // Self checking logic
    if ((count1 == 0) || (count1 > EXP_TIMEOUT_VALUE))
        error_print(1);
    else
        info_print(2);

    // Refresh 2
    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,
               WDT_REFRESH_KEY1);

    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,
               WDT_REFRESH_KEY2);

    count2 = mmio_read(WDT_BASE_ADDR +
                       WDT_COUNT_ADDR);

    // Self checking logic
    if ((count2 == 0) || (count2 > EXP_TIMEOUT_VALUE))
        error_print(2);
    else
        info_print(3);

    // Refresh 3
    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,
               WDT_REFRESH_KEY1);

    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,
               WDT_REFRESH_KEY2);

    count3 = mmio_read(WDT_BASE_ADDR +
                       WDT_COUNT_ADDR);

    // Self checking logic
    if ((count3 == 0) || (count3 > EXP_TIMEOUT_VALUE))
        error_print(3);
    else
        info_print(4);

    // Refresh 4
    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,
               WDT_REFRESH_KEY1);

    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,
               WDT_REFRESH_KEY2);

    count4 = mmio_read(WDT_BASE_ADDR +
                       WDT_COUNT_ADDR);

    // Self checking logic
    if ((count4 == 0) || (count4 > EXP_TIMEOUT_VALUE))
        error_print(4);
    else
        info_print(5);

    send_handshake_to_sv();
}
