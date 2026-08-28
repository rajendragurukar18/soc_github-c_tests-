//==============================================================================
// File        : crc_reg_test.c
// Description : Auto-generated register read/write test
//==============================================================================

#include "peripheral.h"

//------------------------------------------------------------------------
// Register base address / offset / width / mask defines
//------------------------------------------------------------------------
//#define CLK_RST_BASE_ADDR 0x00081000

//#define CLK_DIV_PER_ADDR 0x00  // RW, 3-bit, 31 bit is 1, no clock gating for the clock divider, if it is 0 clock gating, the [2:0] bits dfines the clock division value
#define CLK_DIV_PER_ADDR_WIDTH 3
#define CLK_DIV_PER_ADDR_MASK 0x00000007

//#define CLK_DIV_DEBUG_ADDR 0x04  // RW, 3-bit, 31 bit is 1, no clock gating for the clock divider, if it is 0 clock gating, the [2:0] bits dfines the clock division value
#define CLK_DIV_DEBUG_ADDR_WIDTH 3
#define CLK_DIV_DEBUG_ADDR_MASK 0x00000007

//#define RST_CTRL_ADDR 0x08  // RW, 3-bit, 0th bit is 1 reset is asserted for the core, if it is 0 reset deassert.
#define RST_CTRL_ADDR_WIDTH 3
#define RST_CTRL_ADDR_MASK 0x00000007

//#define CLK_RST_STATUS_ADDR 0x0C  // RO, 6-bit, 1st bit is 1 reset is asserted for the peripheral, if it is 0 reset deassert.
#define CLK_RST_STATUS_ADDR_WIDTH 6
#define CLK_RST_STATUS_ADDR_MASK 0x0000003F

#define TEST_WR_DATA 0xA5A5A5A5

int main(void)
{
    uint32_t wdata;
    uint32_t rdata;
    uint32_t handshake_from_sv_to_c = 0;

    while (handshake_from_sv_to_c == 0) {
        handshake_from_sv_to_c = wait_for_handshake_from_sv();
    }

    // CLK_RST_STATUS_ADDR (0x0C, RO, 6-bit) - 1st bit is 1 reset is asserted for the peripheral, if it is 0 reset deassert.
    rdata = mmio_read(CLK_RST_BASE_ADDR + CLK_RST_STATUS_ADDR);
    if ((rdata & CLK_RST_STATUS_ADDR_MASK) == (0x00000000)){
        error_print(57005);
    }
    info_print(rdata & CLK_RST_STATUS_ADDR_MASK);


    // CLK_DIV_PER_ADDR (0x00, RW, 3-bit) - 31 bit is 1, no clock gating for the clock divider, if it is 0 clock gating, the [2:0] bits dfines the clock division value
    wdata = TEST_WR_DATA;
    mmio_write(CLK_RST_BASE_ADDR + CLK_DIV_PER_ADDR, wdata);
    rdata = mmio_read(CLK_RST_BASE_ADDR + CLK_DIV_PER_ADDR);
    if ((rdata & CLK_DIV_PER_ADDR_MASK) != (wdata & CLK_DIV_PER_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & CLK_DIV_PER_ADDR_MASK);

    // CLK_DIV_DEBUG_ADDR (0x04, RW, 3-bit) - 31 bit is 1, no clock gating for the clock divider, if it is 0 clock gating, the [2:0] bits dfines the clock division value
    wdata = TEST_WR_DATA;
    mmio_write(CLK_RST_BASE_ADDR + CLK_DIV_DEBUG_ADDR, wdata);
    rdata = mmio_read(CLK_RST_BASE_ADDR + CLK_DIV_DEBUG_ADDR);
    if ((rdata & CLK_DIV_DEBUG_ADDR_MASK) != (wdata & CLK_DIV_DEBUG_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & CLK_DIV_DEBUG_ADDR_MASK);

    // RST_CTRL_ADDR (0x08, RW, 3-bit) - 0th bit is 1 reset is asserted for the core, if it is 0 reset deassert.
    wdata = 0xA5A5A5A0;
    mmio_write(CLK_RST_BASE_ADDR + RST_CTRL_ADDR, wdata);
    rdata = mmio_read(CLK_RST_BASE_ADDR + RST_CTRL_ADDR);
    if ((rdata & RST_CTRL_ADDR_MASK) != (wdata & RST_CTRL_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & RST_CTRL_ADDR_MASK);

    
    send_handshake_to_sv();
    return 0;
}
