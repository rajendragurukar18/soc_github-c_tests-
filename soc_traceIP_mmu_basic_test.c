#include "peripheral.h"

//#define IMEM_START_ADDR  0x00000000
//#define IMEM_END_ADDR  	 0x0000FFFF

//// Macros for CSR Access and Setup
//#define WRITE_CSR(csr,wval,rval) 			\
//	asm volatile ("csrrw %0," #csr ", %1" :"=r"(rval): "r"(wval))
//
//#define READ_CSR(csr,rval) 		 		\
//	asm volatile ("csrrs %0," #csr ", x0" : "=r"(rval))

__attribute__((section(".text.page1"), noinline))
void page1(void){
    asm volatile("nop");
}

__attribute__((section(".text.page7"), noinline))
void page7(void){
    asm volatile("nop");
}

__attribute__((section(".text.page8"), noinline))
void page8(void){
    asm volatile("nop");
}

__attribute__((section(".text.page10"), noinline))
void page10(void){
    asm volatile("nop");
}

/*
//=======================TRACE IP REGISTERS SETUP ============================//
void traceIPRegSetup(int blk_sel, evt_cmp, capt_en, win_mode, win_size, win_time){

	//BLOCK_SEL_REG
	mmio_write(0x00088000,blk_sel);

	//EVENT_COMPARE_REG
	mmio_write(0x00088004,evt_cmp);

	//CAPTURE_ENABLE_REG
	mmio_write(0x00088008,capt_en);

	//WINDOW_MODE_SEL_REG
	mmio_write(0x0008800C,win_mode);

	//WINDOW_SIZE_REG
	mmio_write(0x00088010,win_size);

	//WINDOW_TIME_REG
	mmio_write(0x00088014,win_time);

}
*/

int main(){
	
	volatile uint32_t satp_wval = 0xAA800090; //To Enable MMU
	volatile uint32_t satp_rval;
	volatile uint32_t addr;
	volatile uint32_t *ptr;
	volatile uint32_t rd_data;
	volatile uint32_t read_data;
	volatile uint32_t prefetch_en = 0x01;
	volatile uint32_t timeout_en = 0x02;
	volatile uint32_t both_en = 0x03;

	wait_for_handshake_from_sv();

	mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR, DEBUG_PINMUX_CFG);
	mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX1_ADDR, DEBUG_PINMUX_CFG);

	
//=======================TRACE IP REGISTERS SETUP STARTS============================//
	//blk_sel, evt_cmp, capt_en, win_mode, win_size, win_time
	traceIP_Setup(3, 1<<0, 1, 0, 10, 10);

//	//BLOCK_SEL_REG
//	mmio_write(0x00088000,0x03);
//
//	//EVENT_COMPARE_REG
//	mmio_write(0x00088004,1<<0);
//
//	//CAPTURE_ENABLE_REG
//	mmio_write(0x00088008,0x01);
//
//	//WINDOW_MODE_SEL_REG
//	mmio_write(0x0008800C,0x00);
//
//	//WINDOW_SIZE_REG
//	mmio_write(0x00088010,0x05);
//
//	//WINDOW_TIME_REG
//	mmio_write(0x00088014,0x0A);

//=======================TRACE IP REGISTERS SETUP ENDS============================//
	
	//Enabling prefetch and timeout
	mmio_write(0x00080000, both_en);

	//Write
	WRITE_CSR(satp,satp_wval,satp_rval);

	//Read
	READ_CSR(satp,satp_rval);

	//Invalidate TLB
	asm volatile ("sfence.vma");

   	page1();
   	page7();
    	page10();

//	//blk_sel, evt_cmp, capt_en, win_mode, win_size, win_time
	traceIP_Setup(3, 1<<1, 1, 0, 10, 10);
	//EVENT_COMPARE_REG
//	mmio_write(0x00088004,1<<1);

       //Store -- Single VPN for DMEM
	addr=0x00011000;
	ptr =(volatile uint32_t *)addr;
	*ptr = addr;

	//Load  -- Single VPN for DMEM
	addr=0x00012000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;
	
	//Disabling prefetch and timeout
	mmio_write(0x00080000, 0x00);


	//Delay to read data from buffer and to finish simulation
	for (volatile long i = 0; i < 100; i++){
		asm volatile ("nop");
	}


	//Send handshake to SV
    	send_handshake_to_sv();
}


