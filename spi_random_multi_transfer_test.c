#include "peripheral.h"

#define SPI_STATUS_BUSY 0x1
#define SPI_STATUS_DONE 0x2


int main()
{
    
    uint32_t status;
    uint32_t rx_data;
    uint32_t clk_div_value[8] = {2,4,8,16,32,64,128,2};
    uint32_t tx_data[8]       ={0xA5A55A5A,0x12345678,0xDEADBEEF,0xCAFEBABE,0x87654321,0xFFFFFFFF,0x00000001,0x55AA55AA};
    uint32_t exp_rx_data[8]   ={0xA5A55A5A,0x12345678,0xDEADBEEF,0xCAFEBABE,0x87654321,0xFFFFFFFF,0x00000001,0x55AA55AA};
  
    uint32_t i;
  
    for(i = 0; i <8; i++)
       {
    mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR, SPI_PINMUX_CFG);
    mmio_write(SPI_BASE_ADDR + SPI_CLK_DIV_ADDR, clk_div_value[i]);
    mmio_write(SPI_BASE_ADDR + SPI_TX_ADDR, tx_data[i]);
    mmio_write(SPI_BASE_ADDR + SPI_CTRL_ADDR, 0x1);
 

    do
      {
        status = mmio_read(SPI_BASE_ADDR + SPI_STATUS_ADDR);
       
     }
    while (!(status & SPI_STATUS_DONE)&&(status & SPI_STATUS_BUSY));
  

    rx_data = mmio_read(SPI_BASE_ADDR + SPI_RX_ADDR);

    //self checking
    info_print(rx_data);          
    info_print(exp_rx_data[i]);   

    if (rx_data == exp_rx_data[i])
        info_print(1);
    else
        error_print(0);    
   }
    send_handshake_to_sv();

 }


