#include "peripheral.h"

#define STATUS_WRITE_DATA   0x12345678
#define RX_WRITE_DATA       0x87654321
#define TX_WRITE_DATA       0xA5A5A5A5

int main()
{
    uint32_t data;

       mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR, SPI_PINMUX_CFG);
       mmio_write(SPI_BASE_ADDR + SPI_CLK_DIV_ADDR,8);

       mmio_write(SPI_BASE_ADDR + SPI_STATUS_ADDR, STATUS_WRITE_DATA);

       mmio_write(SPI_BASE_ADDR + SPI_RX_ADDR, RX_WRITE_DATA);

       mmio_write(SPI_BASE_ADDR + SPI_TX_ADDR, TX_WRITE_DATA);

       data = mmio_read(SPI_BASE_ADDR + SPI_STATUS_ADDR);

       data = mmio_read(SPI_BASE_ADDR + SPI_RX_ADDR);

       send_handshake_to_sv();

 
}


