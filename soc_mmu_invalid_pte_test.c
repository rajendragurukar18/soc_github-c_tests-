//========================================================
// File        : soc_mmu_invalid_pte_test.c
//========================================================
// Company     : Kyros-Semi Pvt Ltd.
// Project     : Pinaka SoC Verification
// Description : Invalid PTE memory test based on PTE setup (includes CSR SATP setup).
// 
// Author      : Selvakumar R (selvakumar.r@kyros-semi.com)
// Created On  : 26-June-2026
//
// Copyright (c) 2026 Kyros-Semi Pvt Ltd
// Confidential Proprietary Information
//==============================================================================

#include "peripheral.h"

#define DMEM_START_ADDR  0x00010000
#define DMEM_END_ADDR  	 0x0001FFFF
#define PAGE_SIZE 4096

// Macros for CSR Access and Setup
#define WRITE_CSR(csr,wval,rval) 			\
	asm volatile ("csrrw %0," #csr ", %1" :"=r"(rval): "r"(wval))

#define READ_CSR(csr,rval) 		 		\
	asm volatile ("csrrs %0," #csr ", x0" : "=r"(rval))

	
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

//	read_data=mmio_read(0x00080000);
//	info_print(read_data);

	//Write
	WRITE_CSR(satp,satp_wval,satp_rval);

	//Read
	READ_CSR(satp,satp_rval);

	//Invalidate TLB
	asm volatile ("sfence.vma");

	// Self-check
//    	if (satp_rval != satp_wval) {
//		error_print(0);
//		info_print(satp_rval);
//    	} else {
//		info_print(1);
//		info_print(satp_rval);
//	}


       //Load -- Single VPN
       addr=0x0001A000;
       ptr =(volatile uint32_t *)addr;
       rd_data = *ptr;

       //Load -- Single VPN
       addr=0x0001B000;
       ptr =(volatile uint32_t *)addr;
       rd_data = *ptr;


//       if(rd_data != addr) {
//		error_print(0);
//		info_print(rd_data);
//		info_print(addr);
//       }

       //Load -- Single VPN -- INVALID 
       addr=0xFFFFFFFF;
       ptr =(volatile uint32_t *)addr;
       rd_data = *ptr;

       //Load -- Single VPN -- INVALID 
       addr=0xAAAAAAAA;
       ptr =(volatile uint32_t *)addr;
       rd_data = *ptr;

       //Load -- Single VPN -- INVALID 
       addr=0x55555555;
       ptr =(volatile uint32_t *)addr;
       rd_data = *ptr;

       //Store -- Single VPN -- INVALID
       addr=0xFFFFFFFF;
       ptr =(volatile uint32_t *)addr;
       *ptr = addr;

       //Store -- Single VPN -- INVALID
       addr=0xAAAAAAAA;
       ptr =(volatile uint32_t *)addr;
       *ptr = addr;

       //Store -- Single VPN -- INVALID
       addr=0x55555555;
       ptr =(volatile uint32_t *)addr;
       *ptr = addr;

	//Disabling prefetch and timeout
	mmio_write(0x00080000, 0x00);

    	//Send handshake to SV
    	send_handshake_to_sv();
	
	return 0;
}

