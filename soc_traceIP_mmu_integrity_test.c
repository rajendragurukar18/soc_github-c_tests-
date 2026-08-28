#include "peripheral.h"

__attribute__((section(".text.page1"), noinline))
void page1(void){
    asm volatile("nop");
}

__attribute__((section(".text.page2"), noinline))
void page2(void){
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

__attribute__((section(".text.page9"), noinline))
void page9(void){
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
	volatile uint32_t prefetch_en = 0x01;
	volatile uint32_t timeout_en = 0x02;
	volatile uint32_t both_en = 0x03;

	wait_for_handshake_from_sv();

	mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX0_ADDR, DEBUG_PINMUX_CFG);
	mmio_write(GPIO_BASE_ADDR + GPIO_PINMUX1_ADDR, DEBUG_PINMUX_CFG);
	
	// Select EVENT_0 (Prefetch Hit) window_size sample with 5 
	//blk_sel, evt_cmp, capt_en, win_mode, win_size, win_time
	traceIP_Setup(3, 1<<0, 1, 0, 5, 10);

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
    	pageA();

	//Invalidate TLB
	asm volatile ("sfence.vma");

	// Select EVENT_1 (TLB MISS) window_size sample with 5 
	//blk_sel, evt_cmp, capt_en, win_mode, win_size, win_time
	traceIP_Setup(3, 1<<1, 1, 0, 5, 10);

   	page1();

       //Store -- Single VPN for DMEM
	addr=0x00011000;
	ptr =(volatile uint32_t *)addr;
	*ptr = addr;

	//Load  -- Single VPN for DMEM
	addr=0x00012000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;

	//Invalidate TLB
	asm volatile ("sfence.vma");

	// Select EVENT_2 (Valid PTE Response) window_size sample with 5 
	//blk_sel, evt_cmp, capt_en, win_mode, win_size, win_time
	traceIP_Setup(3, 1<<2, 1, 0, 5, 10);

   	page7();
   	page1();
   	page10();

       //Store -- Single VPN for DMEM
	addr=0x00011000;
	ptr =(volatile uint32_t *)addr;
	*ptr = addr;

	//Load  -- Single VPN for DMEM
	addr=0x00012000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;

/*
	// Select EVENT_3 (Invalid PTE Response) window_size sample with 5 
	//blk_sel, evt_cmp, capt_en, win_mode, win_size, win_time
	traceIP_Setup(3, 1<<3, 1, 0, 5, 10);

	for(uint32_t count=0; count<=win_size; count+=1){
		//Invalidate TLB
		asm volatile ("sfence.vma");
	
	   	page9();
	   	page3();
	
	     	//Load  -- Single VPN for DMEM
		addr=0x00013000;
		ptr =(volatile uint32_t *)addr;
		rd_data = *ptr;
	
		//Load  -- Single VPN for DMEM
		addr=0x00019000;
		ptr =(volatile uint32_t *)addr;
		rd_data = *ptr;
	}
*/

/*
	// Select EVENT_5 (page fault) window_size sample with 5 
	//blk_sel, evt_cmp, capt_en, win_mode, win_size, win_time
	traceIP_Setup(3, 1<<5, 1, 0, 5, 10);

	for(uint32_t count=0; count<=win_size; count+=1){
		//Invalidate TLB
		asm volatile ("sfence.vma");
	
	   	page9();
	   	page3();
	
	     	//Load  -- Single VPN for DMEM
		addr=0x00013000;
		ptr =(volatile uint32_t *)addr;
		rd_data = *ptr;
	
		//Load  -- Single VPN for DMEM
		addr=0x00019000;
		ptr =(volatile uint32_t *)addr;
		rd_data = *ptr;
	}
*/

/*
	// Select EVENT_6 (Instruction Permission fault) window_size sample with 5 
	//blk_sel, evt_cmp, capt_en, win_mode, win_size, win_time
	traceIP_Setup(3, 1<<6, 1, 0, 5, 10);

	for(uint32_t count=0; count<=win_size; count+=1){
		//Invalidate TLB
		asm volatile ("sfence.vma");
	
	   	page2();
	   	page4();
	   	page5();	
	}
*/

/*
	// Select EVENT_7 (Memory Permission fault) window_size sample with 5 
	//blk_sel, evt_cmp, capt_en, win_mode, win_size, win_time
	traceIP_Setup(3, 1<<7, 1, 0, 5, 10);

	for(uint32_t count=0; count<=win_size; count+=1){
		//Invalidate TLB
		asm volatile ("sfence.vma");
	
	     	//Load  -- Single VPN for DMEM
		addr=0x00014000;
		ptr =(volatile uint32_t *)addr;
		rd_data = *ptr;

       		//Store -- Single VPN for DMEM
		addr=0x00015000;
		ptr =(volatile uint32_t *)addr;
		*ptr = addr;

		//Load  -- Single VPN for DMEM
		addr=0x00017000;
		ptr =(volatile uint32_t *)addr;
		rd_data = *ptr;

       		//Store -- Single VPN for DMEM
		addr=0x00017000;
		ptr =(volatile uint32_t *)addr;
		*ptr = addr;
	}
*/


	//Disabling prefetch and timeout
	mmio_write(0x00080000, 0x00);

	//Send handshake to SV
    	send_handshake_to_sv();
}


