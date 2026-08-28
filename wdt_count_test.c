#include "peripheral.h"

#define EXP_TIMEOUT_VALUE    30

int main()
{
    uint32_t timeout_data;
    uint32_t count1;
    uint32_t count2;
    uint32_t count3;

    // Program timeout value
    mmio_write(WDT_BASE_ADDR + WDT_TIMEOUT_ADDR,
               EXP_TIMEOUT_VALUE);
   
    for (int i = 0; i < 5000; i++);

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
               WDT_CTRL_ENABLE |
               WDT_CTRL_RESET_EN);

    for (int i = 0; i < 5000; i++);
    
    
    // Read current count
    count1 = mmio_read(WDT_BASE_ADDR +
                       WDT_COUNT_ADDR);

    // Read current count again
    count2 = mmio_read(WDT_BASE_ADDR +
                       WDT_COUNT_ADDR);

    // Self checking logic
    if (count2 > count1)
        error_print(1);
    else
        info_print(2);
   
    for (int i = 0; i < 5000; i++);

    // Perform valid refresh
    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,
               WDT_REFRESH_KEY1);

    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,
               WDT_REFRESH_KEY2);

    for (int i = 0; i < 5000; i++);
    

    // Read count after refresh
    count3 = mmio_read(WDT_BASE_ADDR +
                       WDT_COUNT_ADDR);

    // Self checking logic
    if (count3 != EXP_TIMEOUT_VALUE)
        error_print(2);
    else
        info_print(3);

    send_handshake_to_sv();
}
