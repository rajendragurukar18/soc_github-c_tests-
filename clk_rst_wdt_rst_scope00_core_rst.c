#include "peripheral.h"

int main()
{
    uint32_t read_data;
    uint32_t read_data1;
	uint32_t ctrl_reg;

    mmio_write(WDT_BASE_ADDR + WDT_TIMEOUT_ADDR, 20);

	for (int i=0; i<1000; i++);

//    ctrl_reg = mmio_read(WDT_BASE_ADDR + WDT_CTRL_ADDR); 
//    ctrl_reg = mmio_read(WDT_BASE_ADDR + WDT_CTRL_ADDR); 
	

    /* Core */
    mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,WDT_CTRL_ENABLE |WDT_CTRL_RESET_EN |WDT_SCOPE_CORE);
	mmio_write(WDT_BASE_ADDR + WDT_RESET_WIDTH_ADDR,8);

    read_data1 = mmio_read(CLK_RST_BASE_ADDR + CLK_RST_STATUS_ADDR);
	info_print(read_data1);
    read_data = mmio_read(CLK_RST_BASE_ADDR + RST_CTRL_ADDR);

    send_handshake_to_sv ();
    

 }
