/*#include "peripheral.h"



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

     uint32_t handshake_from_sv_to_c = 0;
   
     
     while (handshake_from_sv_to_c == 0) {
         handshake_from_sv_to_c = wait_for_handshake_from_sv();
     }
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
     if(i==1){i=0;
      mmio_write(CLK_RST_BASE_ADDR + RST_CTRL_ADDR,SOC_RSTN_BIT);
	info_print(0007);
	i=0; }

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


     send_handshake_to_sv();
}
*/

//==============================================================================
//========================================================
// File        : basic_mmio_test.c
//========================================================
// Company     : Kyros-Semi Pvt Ltd.
// Project     : Pinaka SoC Verification
// Description :Basic test to check peripheral connecivity
// 
// Author      : Ganesh K S(ganesh.ks@kyros-semi.com)
// Created On  : 29-May-2026
//
// Copyright (c) 2026 Kyros-Semi Pvt Ltd
// Confidential Proprietary Information
//==============================================================================


#include "peripheral.h"

int main()

{
    uint32_t write_data, read_data;
    uint32_t tx_data = 0xA5;
    uint32_t rx_data;
    uint32_t handshake_from_sv_to_c=0;
    //uint32_t handshake_from_sv_to_c=0;
    
    //Wait for handshake
   // while(handshake_from_sv_to_c==0)
   // {
   //       handshake_from_sv_to_c = wait_for_handshake_from_sv();
   // }


            
    //I2C write
    mmio_write(I2C_BASE_ADDR+I2C_SLV_ADDR_OFFSET,0x50 );//writing slave addr
    mmio_write(I2C_BASE_ADDR+I2C_DATA_IN_OFFSET, 0xA);//writing ino datain
    mmio_write(I2C_BASE_ADDR+I2C_CTRL_OFFSET, 0x1);//writing into control reg
    read_data=mmio_read(I2C_BASE_ADDR+I2C_STATUS_OFFSET);//reading status register
    //printf("Read data from I2C status register is %x\n",read_data);
    //mmio_write(I2C_BASE_ADDR+I2C_STATUS_ADDR, read_data);
    info_print(read_data);
 
      mmio_write(CLK_RST_BASE_ADDR + RST_CTRL_ADDR,SOC_RSTN_BIT);
	info_print(0007);
   
    
    //SPI write
    mmio_write(SPI_BASE_ADDR+SPI_TX_ADDR, 0x87651055);//loading into TX
    mmio_write(SPI_BASE_ADDR+SPI_CTRL_ADDR, 0x3);//writing into control reg
    read_data=mmio_read(SPI_BASE_ADDR+SPI_STATUS_ADDR);
    info_print(read_data);
   // printf("Read data from SPI status register is %x\n",read_data);
   //
    //--------- UART initialization----------

//    mmio_write(UART_BASE_ADDR + UART_LCR_ADDR, UART_LCR_DLAB);

    mmio_write(UART_BASE_ADDR + UART_DLL_ADDR, 0x1B);  // DLL = 27
    mmio_write(UART_BASE_ADDR + UART_DLH_ADDR, 0x00);  // DLH = 0

//    mmio_write(UART_BASE_ADDR + UART_LCR_ADDR, UART_LCR_8BIT);

    mmio_write(UART_BASE_ADDR + UART_FCR_ADDR, 0x00);

    // ------------UART TX test------------------
    //wait for handshake from sv
    
    //Send handshake to SV
    send_handshake_to_sv();

    do {
        read_data = mmio_read(UART_BASE_ADDR + UART_LSR_ADDR);
    } while ((read_data & UART_LSR_THRE) == 0);

    mmio_write(UART_BASE_ADDR + UART_THR_ADDR, tx_data);

    do {
        read_data = mmio_read(UART_BASE_ADDR + UART_LSR_ADDR);
    } while ((read_data & UART_LSR_TEMT) == 0);

    //----------- UART RX test------------------------
    do {
        read_data = mmio_read(UART_BASE_ADDR + UART_LSR_ADDR);
    } while ((read_data & UART_LSR_DR) == 0);

    rx_data = mmio_read(UART_BASE_ADDR + UART_RBR_ADDR);

    read_data = mmio_read(UART_BASE_ADDR + UART_LSR_ADDR);

    

}


