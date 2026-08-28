//==============================================================================
// File        : i2c_mb_wr_test.c
// Description : C mirror of SV random_full_seq for APB-I2C SoC testing
//==============================================================================

#include "peripheral.h"



#define I2C_STATUS_BUSY        0x1

//static uint32_t exp_data[129][257];
//static uint32_t exp_data[128][256];

int main(void)
{   
     uint32_t status;
     uint32_t clk_div_value = 250;
     uint32_t n=128;
     uint32_t n_p=0;
     uint32_t prdata;
     uint32_t slv_addr=0;
     uint32_t reg_addr=0;
     uint32_t data_in=0;
    // uint32_t i=1;
     //uint32_t exp_data[128][256];
     uint32_t act_data;

     uint8_t reg_data[256];

     uint32_t handshake_from_sv_to_c = 0;
   
     
     while (handshake_from_sv_to_c == 0) {
         handshake_from_sv_to_c = wait_for_handshake_from_sv();
     }

     //pinmux configuration
     mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR, I2C_PINMUX_CFG);
     //write
     mmio_write(I2C_BASE_ADDR + I2C_CLKDIV_OFFSET,clk_div_value);

     //slv_addr loop
     for(slv_addr = 0; slv_addr < 128; slv_addr+=1){

        //write to slave registers 
        for(reg_addr=0; reg_addr<256; reg_addr+=4) {
            mmio_write(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET, slv_addr);
            mmio_write(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET, reg_addr);
            mmio_write(I2C_BASE_ADDR + I2C_DATA_IN_OFFSET, data_in);
            mmio_write(I2C_BASE_ADDR + I2C_CTRL_OFFSET, 0x01);
            do {
                status = mmio_read(I2C_BASE_ADDR + I2C_STATUS_OFFSET);
                info_print(status);
            } while ((status & I2C_STATUS_BUSY));
            info_print(57005); //DEAD
            info_print(slv_addr);
            info_print(reg_addr);
           // exp_data[slv_addr][reg_addr] = data_in;
            reg_data[reg_addr]=(data_in >> 24) & 0xFF;
            info_print(57005);
            data_in=data_in+1;
        }
      //read from slave registers
        for(reg_addr=0; reg_addr<256; reg_addr+=4) {
            mmio_write(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET, slv_addr);
            mmio_write(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET, reg_addr);

            mmio_write(I2C_BASE_ADDR + I2C_CTRL_OFFSET, 0x03);
            do {
                status = mmio_read(I2C_BASE_ADDR + I2C_STATUS_OFFSET);
            } while ((status & I2C_STATUS_BUSY));

            prdata=mmio_read(I2C_BASE_ADDR + I2C_DATA_OUT_OFFSET);
    // info_print(i); 
            act_data = prdata & 0xFF;

            if (act_data == reg_data[reg_addr]) {
                info_print(0006);
                n_p=n_p+1;
            }
            else {
                info_print(57005);
                info_print(slv_addr);
                info_print(reg_addr);
                info_print(act_data);
                info_print(reg_data[reg_addr]);

            }
        }
     }

      if (n == n_p) {
         info_print(9999);
         n_p=0;
     }
     send_handshake_to_sv();
}

