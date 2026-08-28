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
     uint32_t slv_addr=10;
     uint32_t reg_addr=20;
     uint32_t data_in=30;
     uint32_t i=1;
     //uint32_t exp_data[128][256];
     uint32_t act_data;
     uint32_t read_data;

     uint8_t reg_data[256];

/*     uint32_t handshake_from_sv_to_c = 0;
   
     
     while (handshake_from_sv_to_c == 0) {
         handshake_from_sv_to_c = wait_for_handshake_from_sv();
     }  */
     //write
     mmio_write(I2C_BASE_ADDR + I2C_CLKDIV_OFFSET,clk_div_value);
     mmio_write(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET, slv_addr);
     mmio_write(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET, reg_addr);
     mmio_write(I2C_BASE_ADDR + I2C_DATA_IN_OFFSET, data_in);

     //read
      read_data = mmio_read(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET);
      info_print(read_data);
      read_data = mmio_read(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET);
      info_print(read_data);
      read_data = mmio_read(I2C_BASE_ADDR + I2C_DATA_IN_OFFSET);
      info_print(read_data);

     //assert soft prst
      mmio_write(CLK_RST_BASE_ADDR + RST_CTRL_ADDR,I2C_RSTN_BIT);
	info_print(0007);
    read_data = mmio_read(CLK_RST_BASE_ADDR + CLK_RST_STATUS_ADDR);
        info_print(read_data);   


     //write
     mmio_write(I2C_BASE_ADDR + I2C_CLKDIV_OFFSET,clk_div_value);
     mmio_write(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET, slv_addr);
     mmio_write(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET, reg_addr);
     mmio_write(I2C_BASE_ADDR + I2C_DATA_IN_OFFSET, data_in);

/*     //read
      read_data = mmio_read(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET);
      info_print(read_data);
      read_data = mmio_read(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET);
      info_print(read_data);
      read_data = mmio_read(I2C_BASE_ADDR + I2C_DATA_IN_OFFSET);
      info_print(read_data);
*/

	//deassert_soft_rst
      mmio_write(CLK_RST_BASE_ADDR + RST_CTRL_ADDR,(!I2C_RSTN_BIT));
    read_data = mmio_read(CLK_RST_BASE_ADDR + CLK_RST_STATUS_ADDR);
        info_print(read_data);   

     //write
     mmio_write(I2C_BASE_ADDR + I2C_CLKDIV_OFFSET,clk_div_value);
     mmio_write(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET, slv_addr);
     mmio_write(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET, reg_addr);
     mmio_write(I2C_BASE_ADDR + I2C_DATA_IN_OFFSET, data_in);

     //read
      read_data = mmio_read(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET);
      info_print(read_data);
      read_data = mmio_read(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET);
      info_print(read_data);
      read_data = mmio_read(I2C_BASE_ADDR + I2C_DATA_IN_OFFSET);
      info_print(read_data);

     //assert soft prst
      mmio_write(CLK_RST_BASE_ADDR + RST_CTRL_ADDR,I2C_RSTN_BIT);
	info_print(0007);
    read_data = mmio_read(CLK_RST_BASE_ADDR + CLK_RST_STATUS_ADDR);
        info_print(read_data);   



     //read
      read_data = mmio_read(I2C_BASE_ADDR + I2C_SLV_ADDR_OFFSET);
      info_print(read_data);
      read_data = mmio_read(I2C_BASE_ADDR + I2C_REG_ADDR_OFFSET);
      info_print(read_data);
      read_data = mmio_read(I2C_BASE_ADDR + I2C_DATA_IN_OFFSET);
      info_print(read_data);


     send_handshake_to_sv();
}
