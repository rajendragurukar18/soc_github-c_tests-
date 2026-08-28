//==============================================================================
// File        : wdt_reg_test.c
// Description : Auto-generated register read/write test
//==============================================================================

#include "peripheral.h"

//------------------------------------------------------------------------
// Register base address / offset / width / mask defines
//------------------------------------------------------------------------
//#define WDT_BASE_ADDR 0x00087000

//#define WDT_CTRL_ADDR 0x00  // RW, 12-bit, Watchdog Control Register (Enable, Reset Enable, Interrupt Enable, Window Enable, etc.)
#define WDT_CTRL_ADDR_WIDTH 12
#define WDT_CTRL_ADDR_MASK 0x00000FFF

//#define WDT_TIMEOUT_ADDR 0x04  // RW, 32-bit, Watchdog Timeout Value Register
#define WDT_TIMEOUT_ADDR_WIDTH 32
#define WDT_TIMEOUT_ADDR_MASK 0xFFFFFFFF

//#define WDT_WINDOW_ADDR 0x08  // RW, 32-bit, Window Watchdog Threshold Register
#define WDT_WINDOW_ADDR_WIDTH 32
#define WDT_WINDOW_ADDR_MASK 0xFFFFFFFF

//#define WDT_REFRESH_ADDR 0x0C  // WO, 8-bit, Watchdog Refresh (Feed) Register
#define WDT_REFRESH_ADDR_WIDTH 8
#define WDT_REFRESH_ADDR_MASK 0x000000FF

//#define WDT_STATUS_ADDR 0x10  // RW, 4-bit, Watchdog Status Register (Timeout, Window Violation, Reset Issued, etc.) (these signals will be updated after 2 wdt clk cycles but refresh error updates quickly bit[2])
#define WDT_STATUS_ADDR_WIDTH 4
#define WDT_STATUS_ADDR_MASK 0x0000000F

//#define WDT_LOCK_ADDR 0x14  // WO, 32-bit, Lock/Unlock Watchdog Configuration
#define WDT_LOCK_ADDR_WIDTH 32
#define WDT_LOCK_ADDR_MASK 0xFFFFFFFF

//#define WDT_COUNT_ADDR 0x18  // RO, 32-bit, Current Watchdog Counter Value
#define WDT_COUNT_ADDR_WIDTH 32
#define WDT_COUNT_ADDR_MASK 0xFFFFFFFF

//#define WDT_RESET_CAUSE_ADDR 0x1C  // RO, 1-bit, Indicates the Cause of the Last Reset
#define WDT_RESET_CAUSE_ADDR_WIDTH 1
#define WDT_RESET_CAUSE_ADDR_MASK 0x00000001

//#define WDT_LAST_PC_ADDR 0x20  // RO, 32-bit, Stores the Last Program Counter Before WDT Reset
#define WDT_LAST_PC_ADDR_WIDTH 32
#define WDT_LAST_PC_ADDR_MASK 0xFFFFFFFF

//#define WDT_BOOT_STATUS_ADDR 0x24  // RO, 2-bit, Boot Status Register After Watchdog Reset
#define WDT_BOOT_STATUS_ADDR_WIDTH 2
#define WDT_BOOT_STATUS_ADDR_MASK 0x00000003

//#define WDT_RESET_WIDTH_ADDR 0x28  // RW, 16-bit, Watchdog Control Register (Enable, Reset Enable, Interrupt Enable, Window Enable, etc.)
#define WDT_RESET_WIDTH_ADDR_WIDTH 16
#define WDT_RESET_WIDTH_ADDR_MASK 0x0000FFFF

#define TEST_WR_DATA 0xA5A5A5A5

int main(void)
{
    uint32_t wdata;
    uint32_t rdata;
    uint32_t handshake_from_sv_to_c = 0;

    while (handshake_from_sv_to_c == 0) {
        handshake_from_sv_to_c = wait_for_handshake_from_sv();
    }

     // WDT_COUNT_ADDR (0x18, RO, 32-bit) - Current Watchdog Counter Value
    rdata = mmio_read(WDT_BASE_ADDR + WDT_COUNT_ADDR);
    if ((rdata & WDT_COUNT_ADDR_MASK) != (0x00000000 & WDT_COUNT_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & WDT_COUNT_ADDR_MASK);

    // WDT_RESET_CAUSE_ADDR (0x1C, RO, 1-bit) - Indicates the Cause of the Last Reset
    rdata = mmio_read(WDT_BASE_ADDR + WDT_RESET_CAUSE_ADDR);
    if ((rdata & WDT_RESET_CAUSE_ADDR_MASK) != (0x00000000 & WDT_RESET_CAUSE_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & WDT_RESET_CAUSE_ADDR_MASK);

    // WDT_LAST_PC_ADDR (0x20, RO, 32-bit) - Stores the Last Program Counter Before WDT Reset
    rdata = mmio_read(WDT_BASE_ADDR + WDT_LAST_PC_ADDR);
    if ((rdata & WDT_LAST_PC_ADDR_MASK) != (0x00000000 & WDT_LAST_PC_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & WDT_LAST_PC_ADDR_MASK);

    // WDT_BOOT_STATUS_ADDR (0x24, RO, 2-bit) - Boot Status Register After Watchdog Reset
    rdata = mmio_read(WDT_BASE_ADDR + WDT_BOOT_STATUS_ADDR);
    if ((rdata & WDT_BOOT_STATUS_ADDR_MASK) != (0x00000000 & WDT_BOOT_STATUS_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & WDT_BOOT_STATUS_ADDR_MASK);

    // WDT_CTRL_ADDR (0x00, RW, 12-bit) - Watchdog Control Register (Enable, Reset Enable, Interrupt Enable, Window Enable, etc.)
    wdata = TEST_WR_DATA;
    mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR, wdata);
    rdata = mmio_read(WDT_BASE_ADDR + WDT_CTRL_ADDR);
    if ((rdata & WDT_CTRL_ADDR_MASK) != (wdata & WDT_CTRL_ADDR_MASK)) {
        error_print(57005);

    }
    info_print(rdata & WDT_CTRL_ADDR_MASK);

    // WDT_TIMEOUT_ADDR (0x04, RW, 32-bit) - Watchdog Timeout Value Register
    wdata = TEST_WR_DATA;
    mmio_write(WDT_BASE_ADDR + WDT_TIMEOUT_ADDR, wdata);
    rdata = mmio_read(WDT_BASE_ADDR + WDT_TIMEOUT_ADDR);
    if ((rdata & WDT_TIMEOUT_ADDR_MASK) != (wdata & WDT_TIMEOUT_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & WDT_TIMEOUT_ADDR_MASK);

    // WDT_WINDOW_ADDR (0x08, RW, 32-bit) - Window Watchdog Threshold Register
    wdata = TEST_WR_DATA;
    mmio_write(WDT_BASE_ADDR + WDT_WINDOW_ADDR, wdata);
    rdata = mmio_read(WDT_BASE_ADDR + WDT_WINDOW_ADDR);
    if ((rdata & WDT_WINDOW_ADDR_MASK) != (wdata & WDT_WINDOW_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & WDT_WINDOW_ADDR_MASK);

    // WDT_REFRESH_ADDR (0x0C, WO, 8-bit) - Watchdog Refresh (Feed) Register
    wdata = TEST_WR_DATA;
    mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR, wdata);
/*
    // WDT_STATUS_ADDR (0x10, RW, 4-bit) - Watchdog Status Register (Timeout, Window Violation, Reset Issued, etc.) (these signals will be updated after 2 wdt clk cycles but refresh error updates quickly bit[2])
    wdata = TEST_WR_DATA;
    mmio_write(WDT_BASE_ADDR + WDT_STATUS_ADDR, wdata);
    rdata = mmio_read(WDT_BASE_ADDR + WDT_STATUS_ADDR);
    if ((rdata & WDT_STATUS_ADDR_MASK) != (wdata & WDT_STATUS_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & WDT_STATUS_ADDR_MASK);
*/
    // WDT_LOCK_ADDR (0x14, WO, 32-bit) - Lock/Unlock Watchdog Configuration
    wdata = TEST_WR_DATA;
    mmio_write(WDT_BASE_ADDR + WDT_LOCK_ADDR, wdata);

   
    // WDT_CTRL_ADDR (0x28, RW, 16-bit) - Watchdog Control Register (Enable, Reset Enable, Interrupt Enable, Window Enable, etc.)
    wdata = TEST_WR_DATA;
    mmio_write(WDT_BASE_ADDR + WDT_RESET_WIDTH_ADDR, wdata);
    rdata = mmio_read(WDT_BASE_ADDR + WDT_RESET_WIDTH_ADDR);
    if ((rdata & WDT_RESET_WIDTH_ADDR_MASK) != (wdata & WDT_RESET_WIDTH_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & WDT_RESET_WIDTH_ADDR_MASK);

    send_handshake_to_sv();
    return 0;
}
