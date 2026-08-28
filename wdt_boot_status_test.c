#include "peripheral.h"

#define EXP_TIMEOUT_VALUE         5
#define EXP_TIMEOUT_FLAG          WDT_STATUS_TIMEOUT_FLAG
#define EXP_BOOT_STATUS_INIT      WDT_BOOT_PREV_RESET_WDT
#define EXP_BOOT_STATUS_CLEAR     0x0
#define EXP_BOOT_STATUS_RECOVERY  WDT_BOOT_RECOVERY_BOOT_REQ

int main()
{
    uint32_t timeout_data;
    uint32_t status;
    uint32_t actual_timeout_flag;
    uint32_t boot_status;
    uint32_t actual_boot_status;

    // Program timeout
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
               WDT_CTRL_ENABLE | WDT_CTRL_RESET_EN);

    for (int i = 0; i < 10000; i++);
    
    status = mmio_read(WDT_BASE_ADDR +
                           WDT_STATUS_ADDR);
    // Get actual timeout flag
    actual_timeout_flag = status &
                          WDT_STATUS_TIMEOUT_FLAG;

    // Self checking logic
    if (actual_timeout_flag != EXP_TIMEOUT_FLAG)
        error_print(1);
    else
        info_print(2);

    // Read boot status
    boot_status = mmio_read(WDT_BASE_ADDR +
                            WDT_BOOT_STATUS_ADDR);

    actual_boot_status = boot_status &
                         WDT_BOOT_PREV_RESET_WDT;

    // Self checking logic
    if (actual_boot_status != EXP_BOOT_STATUS_INIT)
        error_print(2);
    else
        info_print(3);

    // Clear previous watchdog reset status
    mmio_write(WDT_BASE_ADDR + WDT_BOOT_STATUS_ADDR,
               WDT_BOOT_PREV_RESET_WDT);
    for (int i = 0; i < 5000; i++);
    

    // Read boot status
    boot_status = mmio_read(WDT_BASE_ADDR +
                            WDT_BOOT_STATUS_ADDR);

    actual_boot_status = boot_status &
                         WDT_BOOT_PREV_RESET_WDT;

    // Self checking logic
    if (actual_boot_status != EXP_BOOT_STATUS_CLEAR)
        error_print(3);
    else
        info_print(4);

    // Set recovery boot request
    mmio_write(WDT_BASE_ADDR + WDT_BOOT_STATUS_ADDR,
               WDT_BOOT_RECOVERY_BOOT_REQ);

    // Read boot status
    boot_status = mmio_read(WDT_BASE_ADDR +
                            WDT_BOOT_STATUS_ADDR);

    actual_boot_status = boot_status &
                         WDT_BOOT_RECOVERY_BOOT_REQ;

    // Self checking logic
    if (actual_boot_status != EXP_BOOT_STATUS_RECOVERY)
        error_print(4);
    else
        info_print(5);

    send_handshake_to_sv();
}
