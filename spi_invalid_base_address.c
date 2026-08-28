#include "peripheral.h"

#define INVALID_SPI_BASE 0x00085010

int main()
 {
    uint32_t read_data;

    mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR, SPI_PINMUX_CFG);
    mmio_write(SPI_BASE_ADDR + SPI_CLK_DIV_ADDR,8);
    mmio_write(INVALID_SPI_BASE + SPI_TX_ADDR, 0x55);
    read_data = mmio_read(INVALID_SPI_BASE + SPI_STATUS_ADDR);

    send_handshake_to_sv();
}

