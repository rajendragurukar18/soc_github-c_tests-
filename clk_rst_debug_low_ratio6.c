#include "peripheral.h"

int main(void)
{
    uint32_t read_data;
    uint32_t read_data1;
    

    //FORCE DEBUG_SEL AS 0 

    //WRITE INTO PER_ADDR , DEBUG_DIV_ENable is 0 and PER_div ratio is 6
    mmio_write(CLK_RST_BASE_ADDR + CLK_DIV_PER_ADDR, PER_DIV_ENABLE | PER_DIV_RATIO_6);
        info_print(CLK_RST_BASE_ADDR + CLK_DIV_PER_ADDR);  
        info_print(PER_DIV_ENABLE | PER_DIV_RATIO_6);  

    //read from status addr for debug sel 0 addr with ratio 6
    read_data = mmio_read(CLK_RST_BASE_ADDR + CLK_DIV_PER_ADDR);
    read_data1 = mmio_read(CLK_RST_BASE_ADDR + CLK_RST_STATUS_ADDR);
        info_print(read_data);   
        info_print(read_data1); 

    send_handshake_to_sv ();

}

 
