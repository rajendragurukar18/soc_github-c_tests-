#include "peripheral.h"

#define SPI_STATUS_BUSY 0x1
#define SPI_STATUS_DONE 0x2

#define TX_DATA         0xA5A55A5A
#define EXPECTED_RX     0xA5A55A5A


int main()
{
    uint32_t status;
    uint32_t rx_data;

    mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR, SPI_PINMUX_CFG);
    mmio_write(SPI_BASE_ADDR + SPI_CLK_DIV_ADDR,8);
    
    mmio_write(SPI_BASE_ADDR + SPI_TX_ADDR, TX_DATA);
    mmio_write(SPI_BASE_ADDR + SPI_CTRL_ADDR, 0x1);

    do
      {
        status = mmio_read(SPI_BASE_ADDR + SPI_STATUS_ADDR);
    }
    while (!(status & SPI_STATUS_DONE) && (status & SPI_STATUS_BUSY));

    rx_data = mmio_read(SPI_BASE_ADDR +SPI_TX_ADDR);
    rx_data = mmio_read(SPI_BASE_ADDR + SPI_RX_ADDR);
    info_print(rx_data);

    //self checking logic
    if(rx_data!=EXPECTED_RX)
        error_print(0);
    else
        info_print(1);
   
    send_handshake_to_sv();

}

