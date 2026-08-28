//========================================================
// File        : soc_mmu_tlb_replace_test.c
//========================================================
// Company     : Kyros-Semi Pvt Ltd.
// Project     : Pinaka SoC Verification
// Description : TLB Replacement test including CSR SATP setup.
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

void exec_instr_pages(void){
   	page1();
    	page2();
    	page3();
    	page4();
   	page5();
  	page6();
    	page7();
    	page8();
    	page9();
   	page10();
  	page11();
	asm volatile ("nop");
	//Invalidate TLB
	asm volatile ("sfence.vma");
   	page11();
    	page10();
    	page9();
    	page8();
   	page7();
  	page6();
    	page5();
    	page4();
    	page3();
   	page2();
  	page1();
}

void exec_data_pages(void){

	volatile uint32_t addr;
	volatile uint32_t *ptr;
	volatile uint32_t rd_data;

	//STORE OPERATION -- Multiple VPN
	for (addr=DMEM_START_ADDR; addr<=DMEM_END_ADDR; addr+=0x01000) {
		ptr =(volatile uint32_t *)addr;
		*ptr = addr;
	}

	//LOAD OPERATION & CHECK -- Multiple VPN
	for (addr=DMEM_START_ADDR; addr<=DMEM_END_ADDR; addr+=0x1000) {
		ptr =(volatile uint32_t *)addr;
		rd_data = *ptr;
	}

	asm volatile ("nop");
	//Invalidate TLB
	asm volatile ("sfence.vma");

	//LOAD OPERATION & CHECK -- Multiple VPN
	for (addr=DMEM_END_ADDR; addr>=DMEM_START_ADDR; addr-=0x1000) {
		ptr =(volatile uint32_t *)addr;
		rd_data = *ptr;
	}
}

	
int main() {
	volatile uint32_t satp_wval;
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

//	read_data=mmio_read(0x00080000);
//	info_print(read_data);

	//Read & Write SATP
	//WRITE_CSR(satp,satp_wval,satp_rval);
	satp_wval = program_satp_asid(0x0AA);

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

	exec_instr_pages();
	exec_data_pages();

	asm volatile ("sfence.vma");

	exec_instr_pages();
	exec_data_pages();

	//Load  -- Single VPN for DMEM
	addr=0x00080000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;
	//Load  -- Single VPN for DMEM
	addr=0x00081000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;
	//Load  -- Single VPN for DMEM
	addr=0x00082000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;
	//Load  -- Single VPN for DMEM
	addr=0x00083000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;

	//Load  -- Single VPN for DMEM
	addr=0x00084000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;
	//Load  -- Single VPN for DMEM
	addr=0x00085000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;
	//Load  -- Single VPN for DMEM
	addr=0x00086000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;

	//Load  -- Single VPN for DMEM
	addr=0x00087000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;
	//Load  -- Single VPN for DMEM
	addr=0x00088000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;
	//Load  -- Single VPN for DMEM
	addr=0x00089000;
	ptr =(volatile uint32_t *)addr;
	rd_data = *ptr;

	//Disabling prefetch and timeout
	mmio_write(0x00080000, 0x00);

    	//Send handshake to SV
    	send_handshake_to_sv();	
}

