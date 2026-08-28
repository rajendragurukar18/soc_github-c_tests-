#include "peripheral.h"

int main(void)
{
    uint32_t read_data;
    uint32_t read_data1;
    

    //FORCE DEBUG_SEL AS 0 

    //WRITE INTO PER_ADDR , DEBUG_DIV_ENable is 0 and PER_div ratio is 3
    mmio_write(CLK_RST_BASE_ADDR + CLK_DIV_PER_ADDR, PER_DIV_ENABLE | PER_DIV_RATIO_3);
        info_print(CLK_RST_BASE_ADDR + CLK_DIV_PER_ADDR);  
        info_print(PER_DIV_ENABLE | PER_DIV_RATIO_3);  

    //read from status addr for debug sel 0 addr with ratio 3
    read_data = mmio_read(CLK_RST_BASE_ADDR + CLK_DIV_PER_ADDR);
    read_data1 = mmio_read(CLK_RST_BASE_ADDR + CLK_RST_STATUS_ADDR);
        info_print(read_data);   
        info_print(read_data1);
	info_print(00000001);  


    //CHECK WHETHER DEBUG_SEL IS HIGH OR NOT(SHOULD BE 0)
/*    if(read_data & STATUS_DEBUG_SEL_LOW){
        info_print(read_data);
        info_print(STATUS_DEBUG_SEL_LOW);}
    else {
        error_print(read_data);
        error_print(STATUS_DEBUG_SEL_LOW);}

    //CHECK STATUS OF CLK_DIV_PER
    if(read_data & STATUS_CLK_DIV_PER_HIGH){
        info_print(read_data);
        info_print(STATUS_CLK_DIV_PER_HIGH);}
    else {
        error_print(read_data);
        error_print(STATUS_DEBUG_SEL_LOW);}  */

    send_handshake_to_sv ();

}
