//========================================================
// File        : soc_mmu_basic_test.c
//========================================================
// Company     : Kyros-Semi Pvt Ltd.
// Project     : Pinaka SoC Verification
// Description : MMU Basic transaltion test including CSR SATP setup
// 
// Author      : Selvakumar R (selvakumar.r@kyros-semi.com)
// Created On  : 23-June-2026
//
// Copyright (c) 2026 Kyros-Semi Pvt Ltd
// Confidential Proprietary Information
//==============================================================================

#include "peripheral.h"

#define DMEM_START_ADDR  0x00010000
#define DMEM_END_ADDR  	 0x0001FFFF
#define IMEM_START_ADDR  0x00000000
#define IMEM_END_ADDR  	 0x0000FFFF

#define PAGE_SIZE 4096

// Macros for CSR Access and Setup
#define WRITE_CSR(csr,wval,rval) 			\
	asm volatile ("csrrw %0," #csr ", %1" :"=r"(rval): "r"(wval))

#define READ_CSR(csr,rval) 		 		\
	asm volatile ("csrrs %0," #csr ", x0" : "=r"(rval))

__attribute__((section(".text.page1"), noinline))
void page1(void){
    asm volatile("nop");
}

__attribute__((section(".text.page2"), noinline))
void page2(void){
    asm volatile("nop");
}

__attribute__((section(".text.page10"), noinline))
void page10(void){
    asm volatile("nop");
}
	
int main() {
	volatile uint32_t satp_wval = 0xAA800090; //To Enable MMU
	volatile uint32_t satp_rval;
	volatile uint32_t addr;
	volatile uint32_t *ptr;
	volatile uint32_t rd_data;
	uint32_t read_data;
	uint32_t prefetch_en = 0x01;
	uint32_t timeout_en = 0x02;
	uint32_t both_en = 0x03;

	wait_for_handshake_from_sv();
	
	//Enabling prefetch and timeout
	mmio_write(0x00080000, both_en );

	read_data=mmio_read(0x00080000);
//	info_print(read_data);

	//Write
	WRITE_CSR(satp,satp_wval,satp_rval);

	//Read
	READ_CSR(satp,satp_rval);

	//Invalidate TLB
	asm volatile ("sfence.vma");

   	page1();
    	page2();
   	page10();

	// Self-check
//   	if (satp_rval != satp_wval) {
//		error_print(0);
//		info_print(satp_rval);
//    	} else {
//		info_print(1);
//		info_print(satp_rval);
//	}	

       //Store -- Single VPN for DMEM
	addr=0x00011000;
	ptr =(volatile uint32_t *)addr;
	*ptr = addr;

	//Load  -- Single VPN for DMEM
	addr=0x00012000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;

       //Store -- Single VPN for DMEM
	addr=0x00016000;
	ptr =(volatile uint32_t *)addr;
	*ptr = addr;

       //Store -- Single VPN for DMEM
	addr=0x00011000;
	ptr =(volatile uint32_t *)addr;
	*ptr = addr;

	//Load  -- Single VPN for DMEM
	addr=0x00018000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;

	//Load  -- Single VPN for DMEM
	addr=0x00012000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;

	//Load  -- Single VPN for DMEM
	addr=0x0001A000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;

   	page1();
    	page2();
   	page1();
   	page10();
   	page1();

	//Self-check
//	if(rd_data != addr) {
//		error_print(0);
//		info_print(rd_data);
//		info_print(addr);
//	}

//-----------To Disable MMU------------------------//
	satp_wval = 0x2A800090; 

	//Write
	WRITE_CSR(satp,satp_wval,satp_rval);

	//Invalidate TLB
	asm volatile ("sfence.vma");

	//Read
	READ_CSR(satp,satp_rval);

	// Self-check
//    	if (satp_rval != satp_wval) {
//		error_print(0);
//		info_print(satp_rval);
//    	} else {
//		info_print(1);
//		info_print(satp_rval);
//	}

   	page1();
    	page2();

       //Store -- Single VPN for DMEM
	addr=0x00011000;
	ptr =(volatile uint32_t *)addr;
	*ptr = addr;

	//Load  -- Single VPN for DMEM
	addr=0x00012000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;

       //Store -- Single VPN for DMEM
	addr=0x00016000;
	ptr =(volatile uint32_t *)addr;
	*ptr = addr;

	//Load  -- Single VPN for DMEM
	addr=0x00018000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;

	//Load  -- Single VPN for DMEM
	addr=0x0001A000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;


	//Self-check
//	if(rd_data != addr) {
//		error_print(0);
//		info_print(rd_data);
//		info_print(addr);
//	}

	//Disabling prefetch and timeout
	mmio_write(0x00080000, 0x00);

	//Send handshake to SV
    	send_handshake_to_sv();

	return 0;
}






























/*
#define PAGE_SIZE 4096

for (int i = 0; i < 10; i++) {
    volatile uint32_t *addr = (volatile uint32_t *)(DMEM_START_ADR + i * PAGE_SIZE);

    *addr = i;          // store
}

for (int i = 0; i < 10; i++) {
    volatile uint32_t *addr = (volatile uint32_t *)(DMEM_START_ADR + i * PAGE_SIZE);

    uint32_t data = *addr;   // load
}

*/




/*
#include "peripheral.h"

int main()
{
    uint32_t satp_val = 0xAA800090;

    uint32_t rd_data;

    //--------------------------------------------------
    // Enable MMU
    //--------------------------------------------------

    asm volatile(
        "csrrw x0, satp, %0"
        :
        : "r"(satp_val)
    );
    asm volatile("nop");

    asm volatile("sfence.vma");

    //--------------------------------------------------
    // STORE
    //--------------------------------------------------

    volatile uint32_t *va1 =  (volatile uint32_t *)0x00010000;

    *va1 = 0x12345678;

    //--------------------------------------------------
    // LOAD
    //--------------------------------------------------

    rd_data = *va1;

    if(rd_data != 0x12345678)
        return 1;

    //--------------------------------------------------
    // Another VPN
    //--------------------------------------------------
    volatile uint32_t *va2 = (volatile uint32_t *)0x0001FFF0;

    *va2 = 0xDEADBEEF;

    rd_data = *va2;

    if(rd_data != 0xDEADBEEF)
        return 1;

    send_handshake_to_c();

    return 0;
}
*/

