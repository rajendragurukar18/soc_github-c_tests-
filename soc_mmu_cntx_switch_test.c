//========================================================
// File        : soc_mmu_asid_test.c
//========================================================
// Company     : Kyros-Semi Pvt Ltd.
// Project     : Pinaka SoC Verification
// Description : Context switch test for different process with different PPN in PTE, including CSR SATP setup.
// 
// Author      : Selvakumar R (selvakumar.r@kyros-semi.com)
// Created On  : 10-July-2026
//
// Copyright (c) 2026 Kyros-Semi Pvt Ltd
// Confidential Proprietary Information
//==============================================================================

#include "peripheral.h"

#define DMEM_START_ADDR  0x00010000
#define DMEM_END_ADDR  	 0x0001FFFF
#define PTE_BASE_ADDR 	 0x00024000

#define PAGE_SIZE 4096
#define SATP_MODE 1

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

__attribute__((section(".text.page3"), noinline))
void page3(void){
    asm volatile("nop");
}

__attribute__((section(".text.page4"), noinline))
void page4(void){
    asm volatile("nop");
}

__attribute__((section(".text.page5"), noinline))
void page5(void){
    asm volatile("nop");
}

__attribute__((section(".text.page6"), noinline))
void page6(void){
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


__attribute__((section(".text.page11"), noinline))
void page11(void){
    asm volatile("nop");
}

/*
__attribute__((section(".text.page12"), noinline))
void page12(void){
    asm volatile("nop");
}

__attribute__((section(".text.page13"), noinline))
void page13(void){
    asm volatile("nop");
}

__attribute__((section(".text.page14"), noinline))
void page14(void){
    asm volatile("nop");
}

__attribute__((section(".text.page15"), noinline))
void page15(void){
    asm volatile("nop");
}
*/

uint32_t program_satp_asid(uint32_t asid) {

	volatile uint32_t base_ppn = PTE_BASE_ADDR >> 10;
	volatile uint32_t satp_rval;
	volatile uint32_t satp_wval = 	(SATP_MODE << 31) | 
					((asid & 0x1FFU) << 22) | 
					(base_ppn & 0x3FFFFFU);

//	volatile uint32_t satp_wval = 	(SATP_MODE << 31) | (asid << 22) | (base_ppn);

	WRITE_CSR(satp,satp_wval,satp_rval);
	
	return satp_wval;
}

int main() {
	volatile uint32_t satp_wval;
	volatile uint32_t satp_rval;
	volatile uint32_t addr;
	volatile uint32_t *ptr;

	volatile uint32_t rd_data;

	wait_for_handshake_from_sv();

	//Read & Write SATP
	//WRITE_CSR(satp,satp_wval,satp_rval);
	satp_wval = program_satp_asid(0x0AA);

	//Read
	READ_CSR(satp,satp_rval);

	//Invalidate TLB
	asm volatile ("sfence.vma");

    	page8();
   	page7();
    	page10();
    	page1();


       //Store -- Single VPN for DMEM
       addr=0x00011000;
       ptr =(volatile uint32_t *)addr;
       *ptr = addr;

       //Store -- Single VPN for DMEM
       addr=0x00012000;
       ptr =(volatile uint32_t *)addr;
       *ptr = addr;

       //Load -- Single VPN for DMEM
       addr=0x00010000;
       ptr =(volatile uint32_t *)addr;
       rd_data = *ptr;

       //Load -- Single VPN for DMEM
       addr=0x0001C000;
       ptr =(volatile uint32_t *)addr;
       rd_data = *ptr;


	//Changing ASID Value
	satp_wval = program_satp_asid(0x0BB);

    	page8();
   	page7();
    	page10();
    	page1();

       //Store -- Single VPN for DMEM
       addr=0x00011000;
       ptr =(volatile uint32_t *)addr;
       *ptr = addr;

       //Store -- Single VPN for DMEM
       addr=0x00012000;
       ptr =(volatile uint32_t *)addr;
       *ptr = addr;

       //Load -- Single VPN for DMEM
       addr=0x00010000;
       ptr =(volatile uint32_t *)addr;
       rd_data = *ptr;

       //Load -- Single VPN for DMEM
       addr=0x0001C000;
       ptr =(volatile uint32_t *)addr;
       rd_data = *ptr;

       //Send handshake to SV
       send_handshake_to_sv();
		
       wait_for_handshake_from_sv();

	//Invalidate TLB
	asm volatile ("sfence.vma");

    	page8();
   	page7();
    	page10();
    	page1();

       //Store -- Single VPN for DMEM
       addr=0x00011000;
       ptr =(volatile uint32_t *)addr;
       *ptr = addr;

       //Store -- Single VPN for DMEM
       addr=0x00012000;
       ptr =(volatile uint32_t *)addr;
       *ptr = addr;

       //Load -- Single VPN for DMEM
       addr=0x00010000;
       ptr =(volatile uint32_t *)addr;
       rd_data = *ptr;

       //Load -- Single VPN for DMEM
       addr=0x0001C000;
       ptr =(volatile uint32_t *)addr;
       rd_data = *ptr;

    	//Send handshake to SV
    	send_handshake_to_sv();

//	return 0;
}

