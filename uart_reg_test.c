//==============================================================================
// File        : uart_reg_test.c
// Description : Auto-generated register read/write test
//==============================================================================

#include "peripheral.h"

//------------------------------------------------------------------------
// Register base address / offset / width / mask defines
//------------------------------------------------------------------------
//#define UART_BASE_ADDR 0x00083000

//#define UART_THR_ADDR 0x00  // RW, 8-bit
#define UART_THR_ADDR_WIDTH 8
#define UART_THR_ADDR_MASK 0x000000FF

//#define UART_RBR_ADDR 0x00  // RW, 8-bit
#define UART_RBR_ADDR_WIDTH 8
#define UART_RBR_ADDR_MASK 0x000000FF

//#define UART_FCR_ADDR 0x08  // RW, 8-bit
#define UART_FCR_ADDR_WIDTH 8
#define UART_FCR_ADDR_MASK 0x000000FF

//#define UART_LCR_ADDR 0x0C  // RW, 8-bit
#define UART_LCR_ADDR_WIDTH 8
#define UART_LCR_ADDR_MASK 0x000000FF

//#define UART_LSR_ADDR 0x14  // RW, 9-bit
#define UART_LSR_ADDR_WIDTH 9
#define UART_LSR_ADDR_MASK 0x000001FF

//#define UART_DLL_ADDR 0x20  // RW, 8-bit
#define UART_DLL_ADDR_WIDTH 8
#define UART_DLL_ADDR_MASK 0x000000FF

//#define UART_DLH_ADDR 0x24  // RW, 8-bit
#define UART_DLH_ADDR_WIDTH 8
#define UART_DLH_ADDR_MASK 0x000000FF

//#define UART_MDR_ADDR 0x34  // RW, 8-bit
#define UART_MDR_ADDR_WIDTH 8
#define UART_MDR_ADDR_MASK 0x000000FF

#define TEST_WR_DATA 0xA5A5A5A5

int main(void)
{
    uint32_t wdata;
    uint32_t rdata;
    uint32_t handshake_from_sv_to_c = 0;

    while (handshake_from_sv_to_c == 0) {
        handshake_from_sv_to_c = wait_for_handshake_from_sv();
    }
     // UART_LSR_ADDR (0x14, RW, 9-bit)
    wdata = 0b101100000;
   // mmio_write(UART_BASE_ADDR + UART_LSR_ADDR, wdata);
    rdata = mmio_read(UART_BASE_ADDR + UART_LSR_ADDR);
    if ((rdata & UART_LSR_ADDR_MASK) != (wdata & UART_LSR_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & UART_LSR_ADDR_MASK);
    info_print(rdata);

    // UART_THR_ADDR (0x00, WO, 8-bit)
    wdata = TEST_WR_DATA;
    mmio_write(UART_BASE_ADDR + UART_THR_ADDR, wdata);
   // rdata = mmio_read(UART_BASE_ADDR + UART_THR_ADDR);
   // if ((rdata & UART_THR_ADDR_MASK) != (wdata & UART_THR_ADDR_MASK)) {
   //     error_print(57005);
   // }
   // info_print(rdata & UART_THR_ADDR_MASK);

    // UART_RBR_ADDR (0x00, RW, 8-bit)
    wdata = 0x00;
  //  mmio_write(UART_BASE_ADDR + UART_RBR_ADDR, wdata);
    rdata = mmio_read(UART_BASE_ADDR + UART_RBR_ADDR);
    if ((rdata & UART_RBR_ADDR_MASK) != (wdata & UART_RBR_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & UART_RBR_ADDR_MASK);
    info_print(rdata);

    // UART_FCR_ADDR (0x08, WO, 8-bit)
    wdata = TEST_WR_DATA;
    mmio_write(UART_BASE_ADDR + UART_FCR_ADDR, wdata);
  //  rdata = mmio_read(UART_BASE_ADDR + UART_FCR_ADDR);
  //  if ((rdata & UART_FCR_ADDR_MASK) != (wdata & UART_FCR_ADDR_MASK)) {
  //      error_print(57005);
  //  }
  //  info_print(rdata & UART_FCR_ADDR_MASK);

    // UART_LCR_ADDR (0x0C, RW, 8-bit)
    wdata = TEST_WR_DATA;
    mmio_write(UART_BASE_ADDR + UART_LCR_ADDR, wdata);
    rdata = mmio_read(UART_BASE_ADDR + UART_LCR_ADDR);
    if ((rdata & UART_LCR_ADDR_MASK) != (wdata & UART_LCR_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & UART_LCR_ADDR_MASK);

   
    // UART_DLL_ADDR (0x20, RW, 8-bit)
    wdata = TEST_WR_DATA;
    mmio_write(UART_BASE_ADDR + UART_DLL_ADDR, wdata);
    rdata = mmio_read(UART_BASE_ADDR + UART_DLL_ADDR);
    if ((rdata & UART_DLL_ADDR_MASK) != (wdata & UART_DLL_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & UART_DLL_ADDR_MASK);

    // UART_DLH_ADDR (0x24, RW, 8-bit)
    wdata = TEST_WR_DATA;
    mmio_write(UART_BASE_ADDR + UART_DLH_ADDR, wdata);
    rdata = mmio_read(UART_BASE_ADDR + UART_DLH_ADDR);
    if ((rdata & UART_DLH_ADDR_MASK) != (wdata & UART_DLH_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & UART_DLH_ADDR_MASK);

    // UART_MDR_ADDR (0x34, RW, 8-bit)
    wdata = TEST_WR_DATA;
    mmio_write(UART_BASE_ADDR + UART_MDR_ADDR, wdata);
    rdata = mmio_read(UART_BASE_ADDR + UART_MDR_ADDR);
    if ((rdata & UART_MDR_ADDR_MASK) != (wdata & UART_MDR_ADDR_MASK)) {
        error_print(57005);
    }
    info_print(rdata & UART_MDR_ADDR_MASK);

    send_handshake_to_sv();
    return 0;
}
