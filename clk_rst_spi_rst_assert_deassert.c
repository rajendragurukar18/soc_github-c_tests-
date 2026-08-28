#include "peripheral.h"

int main()
{
    uint32_t rd_data;
	uint32_t read_data;

    mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR, SPI_PINMUX_CFG);
    mmio_write(SPI_BASE_ADDR + SPI_CLK_DIV_ADDR,8);


    //--------------------------------------------------------
    // CTRL Register Test
    // Write CPHA=1, CPOL=1 (START=0)
    //--------------------------------------------------------

    mmio_write(SPI_BASE_ADDR + SPI_CTRL_ADDR, 0x6);
    rd_data = mmio_read(SPI_BASE_ADDR + SPI_CTRL_ADDR);
    info_print(rd_data);

    if(rd_data == 0x6)
        info_print(1);      
    else
        error_print(0);     


    //--------------------------------------------------------
    // TX_DATA Register Test
    //--------------------------------------------------------

    mmio_write(SPI_BASE_ADDR + SPI_TX_ADDR, 0x12345678);

    rd_data = mmio_read(SPI_BASE_ADDR + SPI_TX_ADDR);
    info_print(rd_data);

    if(rd_data == 0x12345678)
        info_print(2);      
    else
        info_print(0);      


    //--------------------------------------------------------
    // STATUS Register Test
    // Expect BUSY=0, DONE=0 
    //--------------------------------------------------------

    rd_data = mmio_read(SPI_BASE_ADDR + SPI_STATUS_ADDR);
     info_print(rd_data);

    if(rd_data == 0x00000000)
        info_print(3);      
    else
        info_print(0);      


    //--------------------------------------------------------
    // RX_DATA Register Test
    // Expect reset value = 0
    //--------------------------------------------------------

    rd_data = mmio_read(SPI_BASE_ADDR + SPI_RX_ADDR);
    info_print(rd_data);

    if(rd_data == 0x00000000)
        info_print(4);     
    else
        info_print(0);      

   //asserting soft prst
    mmio_write(CLK_RST_BASE_ADDR + RST_CTRL_ADDR,SPI_RSTN_BIT);
    read_data = mmio_read(CLK_RST_BASE_ADDR + CLK_RST_STATUS_ADDR);
        info_print(read_data);   

/*
   //writing into reg after rst is asserted
    mmio_write(SPI_BASE_ADDR + SPI_CTRL_ADDR, 0x6);
    rd_data = mmio_read(SPI_BASE_ADDR + SPI_CTRL_ADDR);
    info_print(rd_data);

    mmio_write(SPI_BASE_ADDR + SPI_TX_ADDR, 0x12345678);
    rd_data = mmio_read(SPI_BASE_ADDR + SPI_TX_ADDR);
    info_print(rd_data);


    rd_data = mmio_read(SPI_BASE_ADDR + SPI_STATUS_ADDR);
     info_print(rd_data);

    rd_data = mmio_read(SPI_BASE_ADDR + SPI_RX_ADDR);
    info_print(rd_data);
*/
   //Deasserting soft prst 
    mmio_write(CLK_RST_BASE_ADDR + RST_CTRL_ADDR,(!SPI_RSTN_BIT));
    read_data = mmio_read(CLK_RST_BASE_ADDR + CLK_RST_STATUS_ADDR);
        info_print(read_data);   


   //writing into reg after rst is Deasserted


    mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR, SPI_PINMUX_CFG);
    mmio_write(SPI_BASE_ADDR + SPI_CLK_DIV_ADDR,8);


    //--------------------------------------------------------
    // CTRL Register Test
    // Write CPHA=1, CPOL=1 (START=0)
    //--------------------------------------------------------

    mmio_write(SPI_BASE_ADDR + SPI_CTRL_ADDR, 0x6);
    rd_data = mmio_read(SPI_BASE_ADDR + SPI_CTRL_ADDR);
    info_print(rd_data);

    if(rd_data == 0x6)
        info_print(1);      
    else
        error_print(0);     


    //--------------------------------------------------------
    // TX_DATA Register Test
    //--------------------------------------------------------

    mmio_write(SPI_BASE_ADDR + SPI_TX_ADDR, 0x12345678);

    rd_data = mmio_read(SPI_BASE_ADDR + SPI_TX_ADDR);
    info_print(rd_data);

    if(rd_data == 0x12345678)
        info_print(2);      
    else
        info_print(0);      


    //--------------------------------------------------------
    // STATUS Register Test
    // Expect BUSY=0, DONE=0 
    //--------------------------------------------------------

    rd_data = mmio_read(SPI_BASE_ADDR + SPI_STATUS_ADDR);
     info_print(rd_data);

    if(rd_data == 0x00000000)
        info_print(3);      
    else
        info_print(0);      


    //--------------------------------------------------------
    // RX_DATA Register Test
    // Expect reset value = 0
    //--------------------------------------------------------

    rd_data = mmio_read(SPI_BASE_ADDR + SPI_RX_ADDR);
    info_print(rd_data);

    if(rd_data == 0x00000000)
        info_print(4);     
    else
        info_print(0);      

  
    send_handshake_to_sv();

 }
