//==============================================================================
// File        : i2c_mb_wr_test.c
// Description : C mirror of SV random_full_seq for APB-I2C SoC testing
//==============================================================================

#include "peripheral.h"



#define I2C_STATUS_BUSY        0x1

int main(void)
{   
     uint32_t status;
     uint32_t clk_div_value = 0;
     uint32_t prdata;
     uint32_t slv_addr=0;
     uint32_t reg_addr=0;
     uint32_t data_in=0;
        
     
     uint32_t handshake_from_sv_to_c = 0;
   
     
     while (handshake_from_sv_to_c == 0) {
         handshake_from_sv_to_c = wait_for_handshake_from_sv();
     }

            //pinmux configuration
            mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR, I2C_PINMUX_CFG);

            //---------set1---------------------------------------
            //clk_div_value 
            mmio_write(I2C_BASE_ADDR + I2C_CLKDIV_OFFSET,clk_div_value);

            //write to slave registers 
            mmio_write(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET, slv_addr);
            mmio_write(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET, reg_addr);
            mmio_write(I2C_BASE_ADDR + I2C_DATA_IN_OFFSET, data_in);
            mmio_write(I2C_BASE_ADDR + I2C_CTRL_OFFSET, 0x01);
            do {
                status = mmio_read(I2C_BASE_ADDR + I2C_STATUS_OFFSET);
            } while ((status & I2C_STATUS_BUSY));


            //read from slave registers
            mmio_write(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET, slv_addr);
            mmio_write(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET, reg_addr);

            mmio_write(I2C_BASE_ADDR + I2C_CTRL_OFFSET, 0x03);
            do {
                status = mmio_read(I2C_BASE_ADDR + I2C_STATUS_OFFSET);
            } while ((status & I2C_STATUS_BUSY));

            prdata=mmio_read(I2C_BASE_ADDR + I2C_DATA_OUT_OFFSET);
          // info_print(57005);
 

            //---------set2---------------------------------------
            slv_addr=127;
            reg_addr=255;
            data_in=4294967295;
            clk_div_value=250;
            //clk_div_value 
            mmio_write(I2C_BASE_ADDR + I2C_CLKDIV_OFFSET,clk_div_value);

            //write to slave registers 
            mmio_write(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET, slv_addr);
            mmio_write(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET, reg_addr);
            mmio_write(I2C_BASE_ADDR + I2C_DATA_IN_OFFSET, data_in);
            mmio_write(I2C_BASE_ADDR + I2C_CTRL_OFFSET, 0x05);
            do {
                status = mmio_read(I2C_BASE_ADDR + I2C_STATUS_OFFSET);
            } while ((status & I2C_STATUS_BUSY));


            //read from slave registers
            mmio_write(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET, slv_addr);
            mmio_write(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET, reg_addr);

            mmio_write(I2C_BASE_ADDR + I2C_CTRL_OFFSET, 0x07);
            do {
                status = mmio_read(I2C_BASE_ADDR + I2C_STATUS_OFFSET);
            } while ((status & I2C_STATUS_BUSY));

            prdata=mmio_read(I2C_BASE_ADDR + I2C_DATA_OUT_OFFSET);


            //---------set3---------------------------------------
            slv_addr=0;
            reg_addr=0;
            data_in=0;
            clk_div_value=8;
            //clk_div_value 
            mmio_write(I2C_BASE_ADDR + I2C_CLKDIV_OFFSET,clk_div_value);

            //write to slave registers 
            mmio_write(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET, slv_addr);
            mmio_write(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET, reg_addr);
            mmio_write(I2C_BASE_ADDR + I2C_DATA_IN_OFFSET, data_in);
            mmio_write(I2C_BASE_ADDR + I2C_CTRL_OFFSET, 0x01);
            do {
                status = mmio_read(I2C_BASE_ADDR + I2C_STATUS_OFFSET);
            } while ((status & I2C_STATUS_BUSY));


            //read from slave registers
            mmio_write(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET, slv_addr);
            mmio_write(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET, reg_addr);

            mmio_write(I2C_BASE_ADDR + I2C_CTRL_OFFSET, 0x03);
            do {
                status = mmio_read(I2C_BASE_ADDR + I2C_STATUS_OFFSET);
            } while ((status & I2C_STATUS_BUSY));

            prdata=mmio_read(I2C_BASE_ADDR + I2C_DATA_OUT_OFFSET);

            
            //---------set4---------------------------------------
            slv_addr=127;
            reg_addr=255;
            data_in=4294967295;
            clk_div_value=5;
            //clk_div_value 
            mmio_write(I2C_BASE_ADDR + I2C_CLKDIV_OFFSET,clk_div_value);

            //write to slave registers 
            mmio_write(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET, slv_addr);
            mmio_write(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET, reg_addr);
            mmio_write(I2C_BASE_ADDR + I2C_DATA_IN_OFFSET, data_in);
            mmio_write(I2C_BASE_ADDR + I2C_CTRL_OFFSET, 0x05);
            do {
                status = mmio_read(I2C_BASE_ADDR + I2C_STATUS_OFFSET);
            } while ((status & I2C_STATUS_BUSY));


            //read from slave registers
            mmio_write(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET, slv_addr);
            mmio_write(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET, reg_addr);

            mmio_write(I2C_BASE_ADDR + I2C_CTRL_OFFSET, 0x07);
            do {
                status = mmio_read(I2C_BASE_ADDR + I2C_STATUS_OFFSET);
            } while ((status & I2C_STATUS_BUSY));

            prdata=mmio_read(I2C_BASE_ADDR + I2C_DATA_OUT_OFFSET);
           // info_print(57005);


    send_handshake_to_sv();
}

