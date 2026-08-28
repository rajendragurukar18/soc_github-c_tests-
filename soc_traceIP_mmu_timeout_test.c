#include "peripheral.h"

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

int main(){
	
	volatile uint32_t satp_wval = 0xAA800090; //To Enable MMU
	volatile uint32_t satp_rval;
	volatile uint32_t addr;
	volatile uint32_t *ptr;
	volatile uint32_t rd_data;
	volatile uint32_t read_data;
//	volatile uint32_t prefetch_en = 0x01;
	volatile uint32_t timeout_en = 0x02;
//	volatile uint32_t both_en = 0x03;

	wait_for_handshake_from_sv();

	mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR, DEBUG_PINMUX_CFG);
	mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX1_ADDR, DEBUG_PINMUX_CFG);

	
	//TRACE IP REGISTERS SETUP
	//blk_sel, evt_cmp, capt_en, win_mode, win_size, win_time
	traceIP_Setup(3, 1<<4, 1, 0, 5, 10);

	
	//Enabling prefetch and timeout
	mmio_write(0x00080000, timeout_en);

	//Write
	WRITE_CSR(satp,satp_wval,satp_rval);

	//Read
	READ_CSR(satp,satp_rval);

	//Invalidate TLB
	asm volatile ("sfence.vma");

   	page1();
   	page7();
    	page10();

       //Store -- Single VPN for DMEM
	addr=0x00011000;
	ptr =(volatile uint32_t *)addr;
	*ptr = addr;

	//Load  -- Single VPN for DMEM
	addr=0x00012000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;


	//TRACE IP REGISTERS SETUP
	//WINDOW_MODE_SEL_REG
	mmio_write(0x0008800C,0x01);

	//Invalidate TLB
	asm volatile ("sfence.vma");

   	page1();
   	page7();
    	page10();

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


