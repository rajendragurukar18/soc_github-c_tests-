#include "peripheral.h"

#define SPI_STATUS_BUSY 0x1
#define SPI_STATUS_DONE 0x2
#define EXP_RX0 0xA5A55A5A
#define EXP_RX1 0x12345678
#define EXP_RX2 0xDEADBEEF
#define EXP_RX3 0xCAFEBABE


int main()
{
    uint32_t status;
    uint32_t rx_data;

    // Mode0: START=1, CPHA=0, CPOL=0
    mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR, SPI_PINMUX_CFG);
    mmio_write(SPI_BASE_ADDR + SPI_CLK_DIV_ADDR,8);
    mmio_write(SPI_BASE_ADDR + SPI_TX_ADDR, 0x55);
    mmio_write(SPI_BASE_ADDR + SPI_CTRL_ADDR, 0x01);
    do
    {
        status = mmio_read(SPI_BASE_ADDR + SPI_STATUS_ADDR);
    }
    while (!(status & SPI_STATUS_DONE) && (status & SPI_STATUS_BUSY));
    rx_data = mmio_read(SPI_BASE_ADDR + SPI_RX_ADDR);

    //self checking logic
    if(rx_data!=EXP_RX0)
        error_print(0);
    else
       info_print(1);
    

    // Mode1: START=1, CPHA=1, CPOL=0
    mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR, SPI_PINMUX_CFG);
    mmio_write(SPI_BASE_ADDR + SPI_CLK_DIV_ADDR,10);
    mmio_write(SPI_BASE_ADDR + SPI_TX_ADDR, 0xA5);
    mmio_write(SPI_BASE_ADDR + SPI_CTRL_ADDR, 0x03);
    do
     {
        status = mmio_read(SPI_BASE_ADDR + SPI_STATUS_ADDR);
    }
    while (!(status & SPI_STATUS_DONE) && (status & SPI_STATUS_BUSY));
    rx_data = mmio_read(SPI_BASE_ADDR + SPI_RX_ADDR);

    //self checking logic
    if(rx_data!=EXP_RX1)
        error_print(0);
    else
        info_print(2);


    // Mode2: START=1, CPHA=0, CPOL=1
    mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR, SPI_PINMUX_CFG);
    mmio_write(SPI_BASE_ADDR + SPI_CLK_DIV_ADDR,12);
    mmio_write(SPI_BASE_ADDR + SPI_TX_ADDR, 0x5A);
    mmio_write(SPI_BASE_ADDR + SPI_CTRL_ADDR, 0x05);
     do
    {
        status = mmio_read(SPI_BASE_ADDR + SPI_STATUS_ADDR);
    }
    while (!(status & SPI_STATUS_DONE) && (status & SPI_STATUS_BUSY));
    rx_data = mmio_read(SPI_BASE_ADDR + SPI_RX_ADDR);

    //self checking logic
    if(rx_data!=EXP_RX2)
        error_print(0);
    else
        info_print(3);


    // Mode3: START=1, CPHA=1, CPOL=1
    mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR, SPI_PINMUX_CFG);
    mmio_write(SPI_BASE_ADDR + SPI_CLK_DIV_ADDR,14);
    mmio_write(SPI_BASE_ADDR + SPI_TX_ADDR, 0xFF);
    mmio_write(SPI_BASE_ADDR + SPI_CTRL_ADDR, 0x07);
    do
     {
        status = mmio_read(SPI_BASE_ADDR + SPI_STATUS_ADDR);
    }
    while (!(status & SPI_STATUS_DONE) && (status & SPI_STATUS_BUSY));
    rx_data = mmio_read(SPI_BASE_ADDR + SPI_RX_ADDR);

    //self checking logic
    if(rx_data!=EXP_RX3)
        error_print(0);
    else
       info_print(4);


    send_handshake_to_sv();
}


