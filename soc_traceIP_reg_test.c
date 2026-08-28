#include "peripheral.h"

int main(){
	volatile uint32_t read_data;

//	wait_for_handshake_from_sv();
	
	//BLOCK_SEL_REG
	mmio_write(0x00088000,0x01);

	read_data=mmio_read(0x00088000);
	info_print(read_data);
	//Self-check
	if(read_data != 0x01) {
		error_print(0);
		info_print(read_data);
	}
//--------------------------------------------

	//EVENT_COMPARE_REG
	mmio_write(0x00088004,0x04);

	read_data=mmio_read(0x00088004);
	info_print(read_data);
	//Self-check
	if(read_data != 0x04) {
		error_print(0);
		info_print(read_data);
	}
//--------------------------------------------

	//CAPTURE_ENABLE_REG
	mmio_write(0x00088008,0x01);

	read_data=mmio_read(0x00088008);
	info_print(read_data);
	//Self-check
	if(read_data != 0x01) {
		error_print(0);
		info_print(read_data);
	}
//--------------------------------------------

	//WINDOW_MODE_SEL_REG
	mmio_write(0x0008800C,0x01);

	read_data=mmio_read(0x0008800C);
	info_print(read_data);
	//Self-check
	if(read_data != 0x01) {
		error_print(0);
		info_print(read_data);
	}
//--------------------------------------------

	//WINDOW_SIZE_REG
	mmio_write(0x00088010,0x10);

	read_data=mmio_read(0x00088010);
	info_print(read_data);
	//Self-check
	if(read_data != 0x10) {
		error_print(0);
		info_print(read_data);
	}
//--------------------------------------------

	//WINDOW_TIME_REG
	mmio_write(0x00088014,0x14);

	read_data=mmio_read(0x00088014);
	info_print(read_data);
	//Self-check
	if(read_data != 0x14) {
		error_print(0);
		info_print(read_data);
	}
//--------------------------------------------

	//STATUS_REG
//	read_data=mmio_read(0x00088018);
//	info_print(read_data);
//--------------------------------------------

	//Send handshake to SV
    	send_handshake_to_sv();
}
