//==============================================================================
// File        : i2c_write_rand_tc.c
// Description : C mirror of SV random_full_seq for APB-I2C SoC testing
//==============================================================================

#include "peripheral.h"

//above should be kept in periheral.h
#define I2C_INVALID_ADDR_11    0x11
#define I2C_INVALID_ADDR_13    0x13


int main(void)
{
    uint32_t handshake_from_sv_to_c = 0;
    uint32_t clk_div_value=250;
   
    while (handshake_from_sv_to_c == 0) {
        handshake_from_sv_to_c = wait_for_handshake_from_sv();
    }
    
     //pinmux configuration
     mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR, I2C_PINMUX_CFG);
    mmio_write(I2C_BASE_ADDR + I2C_CLKDIV_OFFSET,clk_div_value);
    mmio_write(I2C_BASE_ADDR + I2C_INVALID_ADDR_11, 0x12345678);
    mmio_write(I2C_BASE_ADDR + I2C_INVALID_ADDR_13, 0x87654321);
    mmio_write(I2C_BASE_ADDR + I2C_STATUS_OFFSET, 0x0);
    mmio_write(I2C_BASE_ADDR + I2C_DATA_OUT_OFFSET, 0x0);

    send_handshake_to_sv();

}


