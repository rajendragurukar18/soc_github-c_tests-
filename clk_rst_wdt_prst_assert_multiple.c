#include "peripheral.h"

int main(void)
{
    uint32_t read_data;
    uint32_t read_data1;
/*    uint32_t handshake_from_sv_to_c = 0;


        info_print(000000);   
    while(handshake_from_sv_to_c==0)
    {
        handshake_from_sv_to_c = wait_for_handshake_from_sv();
    }  */
        info_print(111111);

	mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,WDT_CTRL_ENABLE);
	mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,WDT_CTRL_RESET_EN);
	mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,WDT_CTRL_WINDOW_EN);
	mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,WDT_CTRL_DBG_FREEZE_EN);
	mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,WDT_CTRL_LOCK_EN);
	mmio_write(WDT_BASE_ADDR + WDT_TIMEOUT_ADDR,20);
	mmio_write(WDT_BASE_ADDR + WDT_WINDOW_ADDR,10);
	mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,WDT_REFRESH_KEY1);
	mmio_write(WDT_BASE_ADDR + WDT_LOCK_ADDR,WDT_UNLOCK_KEY);
	mmio_write(WDT_BASE_ADDR + WDT_COUNT_ADDR,30);


	read_data = mmio_read(WDT_BASE_ADDR + WDT_CTRL_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_TIMEOUT_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_WINDOW_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_REFRESH_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_LOCK_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_COUNT_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_STATUS_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_LAST_PC_ADDR);

     //asserting soft prst
	 mmio_write(CLK_RST_BASE_ADDR + RST_CTRL_ADDR,PER_RSTN_BIT);
    read_data = mmio_read(CLK_RST_BASE_ADDR + CLK_RST_STATUS_ADDR);
        info_print(read_data);   


	mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,WDT_CTRL_ENABLE);
	mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,WDT_CTRL_RESET_EN);
	mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,WDT_CTRL_WINDOW_EN);
	mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,WDT_CTRL_DBG_FREEZE_EN);
	mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,WDT_CTRL_LOCK_EN);
	mmio_write(WDT_BASE_ADDR + WDT_TIMEOUT_ADDR,20);
	mmio_write(WDT_BASE_ADDR + WDT_WINDOW_ADDR,10);
	mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,WDT_REFRESH_KEY1);
	mmio_write(WDT_BASE_ADDR + WDT_LOCK_ADDR,WDT_UNLOCK_KEY);
	mmio_write(WDT_BASE_ADDR + WDT_COUNT_ADDR,30);

	//deasserting soft prst
	 mmio_write(CLK_RST_BASE_ADDR + RST_CTRL_ADDR,(!PER_RSTN_BIT));
    read_data = mmio_read(CLK_RST_BASE_ADDR + CLK_RST_STATUS_ADDR);
        info_print(read_data);   

	
	mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,WDT_CTRL_ENABLE);
	mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,WDT_CTRL_RESET_EN);
	mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,WDT_CTRL_WINDOW_EN);
	mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,WDT_CTRL_DBG_FREEZE_EN);
	mmio_write(WDT_BASE_ADDR + WDT_CTRL_ADDR,WDT_CTRL_LOCK_EN);
	mmio_write(WDT_BASE_ADDR + WDT_TIMEOUT_ADDR,20);
	mmio_write(WDT_BASE_ADDR + WDT_WINDOW_ADDR,10);
	mmio_write(WDT_BASE_ADDR + WDT_REFRESH_ADDR,WDT_REFRESH_KEY1);
	mmio_write(WDT_BASE_ADDR + WDT_LOCK_ADDR,WDT_UNLOCK_KEY);
	mmio_write(WDT_BASE_ADDR + WDT_COUNT_ADDR,30);


	read_data = mmio_read(WDT_BASE_ADDR + WDT_CTRL_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_TIMEOUT_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_WINDOW_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_REFRESH_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_LOCK_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_COUNT_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_STATUS_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_LAST_PC_ADDR);


     //asserting soft prst
	 mmio_write(CLK_RST_BASE_ADDR + RST_CTRL_ADDR,PER_RSTN_BIT);
    read_data = mmio_read(CLK_RST_BASE_ADDR + CLK_RST_STATUS_ADDR);
        info_print(read_data);   


	read_data = mmio_read(WDT_BASE_ADDR + WDT_CTRL_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_TIMEOUT_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_WINDOW_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_REFRESH_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_LOCK_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_COUNT_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_STATUS_ADDR);
	read_data = mmio_read(WDT_BASE_ADDR + WDT_LAST_PC_ADDR);

	send_handshake_to_sv();
}

