//==============================================================================
// File        : spi_reg_test.c
// Description : Auto-generated register read/write test
//==============================================================================

#include "peripheral.h"

//------------------------------------------------------------------------
// Register base address / offset / width / mask defines
//------------------------------------------------------------------------
//#define SPI_BASE_ADDR 0x00085000

//#define SPI_TX_ADDR 0x04  // RW, 32-bit, [31:0] transmitted data in MOSI line
#define SPI_TX_ADDR_WIDTH 32
#define SPI_TX_ADDR_MASK 0xFFFFFFFF

//#define SPI_STATUS_ADDR 0x08  // RO, 2-bit, [0] bit spi busy, [1] bit is spi done flag, [31:2] reserved
#define SPI_STATUS_ADDR_WIDTH 2
#define SPI_STATUS_ADDR_MASK 0x00000003

//#define SPI_RX_ADDR 0x0c  // RO, 32-bit, [31:0] received data in MISO line
#define SPI_RX_ADDR_WIDTH 32
#define SPI_RX_ADDR_MASK 0xFFFFFFFF

//#define SPI_CLK_DIV_ADDR 0X10  // RW, 8-bit
#define SPI_CLK_DIV_ADDR_WIDTH 8
#define SPI_CLK_DIV_ADDR_MASK 0x000000FF

#define TEST_WR_DATA 0xA5A5A5A5

int main(void)
{
    uint32_t wdata;
    uint32_t rdata;
    uint32_t handshake_from_sv_to_c = 0;

    while (handshake_from_sv_to_c == 0) {
        handshake_from_sv_to_c = wait_for_handshake_from_sv();
    }

    // SPI_TX_ADDR (0x04, RW, 32-bit) - [31:0] transmitted data in MOSI line
    wdata = TEST_WR_DATA;
    mmio_write(SPI_BASE_ADDR + SPI_TX_ADDR, wdata);
    rdata = mmio_read(SPI_BASE_ADDR + SPI_TX_ADDR);
    if ((rdata & SPI_TX_ADDR_MASK) != (wdata & SPI_TX_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & SPI_TX_ADDR_MASK);

    // SPI_STATUS_ADDR (0x08, RO, 2-bit) - [0] bit spi busy, [1] bit is spi done flag, [31:2] reserved
    rdata = mmio_read(SPI_BASE_ADDR + SPI_STATUS_ADDR);
    if ((rdata & SPI_STATUS_ADDR_MASK) != (0x0 & SPI_STATUS_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & SPI_STATUS_ADDR_MASK);

    // SPI_RX_ADDR (0x0c, RO, 32-bit) - [31:0] received data in MISO line
    rdata = mmio_read(SPI_BASE_ADDR + SPI_RX_ADDR);
    if ((rdata & SPI_RX_ADDR_MASK) != (0x0 & SPI_RX_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & SPI_RX_ADDR_MASK);

    // SPI_CLK_DIV_ADDR (0X10, RW, 8-bit)
    wdata = TEST_WR_DATA;
    mmio_write(SPI_BASE_ADDR + SPI_CLK_DIV_ADDR, wdata);
    rdata = mmio_read(SPI_BASE_ADDR + SPI_CLK_DIV_ADDR);
    if ((rdata & SPI_CLK_DIV_ADDR_MASK) != (wdata & SPI_CLK_DIV_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & SPI_CLK_DIV_ADDR_MASK);

    send_handshake_to_sv();
    return 0;
}
