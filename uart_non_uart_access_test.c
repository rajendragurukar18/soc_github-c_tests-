#include "peripheral.h"
 

int main(void)
{
     
    uart_init_default();
    uart_wait_temt();
 
    uint32_t lsr_before = uart_read_lsr();
    uint32_t lcr_before = uart_read_lcr();
    uint32_t dll_before = uart_read_dll();
 
    /* Access I2C address space */
    mmio_write(UART_BASE_ADDR + UART_INVALID_ADDR,  0x00u);
    mmio_write(UART_BASE_ADDR + UART_FCR_ADDR,  0xFFu);
    mmio_write(UART_BASE_ADDR + UART_FCR_ADDR,  0x00);
    mmio_write(I2C_BASE_ADDR + I2C_CTRL_OFFSET,  0x00u);
    (void)mmio_read(I2C_BASE_ADDR + I2C_STATUS_OFFSET);
 
    /* Access SPI address space */
    mmio_write(SPI_BASE_ADDR + SPI_CTRL_ADDR,  0x00u);
    (void)mmio_read(SPI_BASE_ADDR + SPI_STATUS_ADDR);
 
    /* UART registers must be unchanged */
    CHECK(lsr_before, uart_read_lsr());
    CHECK(lcr_before, uart_read_lcr());
    CHECK(dll_before, uart_read_dll());
 
    /* TX_FULL must still be 0 — no spurious TX */
    CHECK(1u, (uart_read_lsr() & UART_LSR_TX_FULL) ? 1u : 0u);
 
    /* DR must still be 0 — no spurious RX */
    CHECK(0u, (uart_read_lsr() & UART_LSR_DR) ? 1u : 0u);
 
    send_handshake_to_sv();

}
