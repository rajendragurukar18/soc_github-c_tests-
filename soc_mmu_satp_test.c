//========================================================
// File        : soc_mmu_satp_test.c
//========================================================
// Company     : Kyros-Semi Pvt Ltd.
// Project     : Pinaka SoC Verification
// Description : Basic test to CSR SATP SETUP (Write & Read) 
// 
// Author      : Selvakumar R (selvakumar.r@kyros-semi.com)
// Created On  : 11-June-2026
//
// Copyright (c) 2026 Kyros-Semi Pvt Ltd
// Confidential Proprietary Information
//==============================================================================

#include "peripheral.h"

int main()
{
	uint32_t satp_val = 0xAA800090;
	uint32_t satp_rd;

	uint32_t read_data;
	uint32_t prefetch_en = 0x01;
	uint32_t timeout_en = 0x02;
	uint32_t both_en = 0x03;

	wait_for_handshake_from_sv();

	//Enabling prefetch and timeout
	mmio_write(0x00080000, both_en );

	read_data=mmio_read(0x00080000);
	info_print(read_data);

	//WRITE
	asm volatile("csrrw %0, satp, %1" 
			:"=r"(satp_rd)
			: "r"(satp_val)
		);

	// Self-check
    	if (satp_rd != satp_val) {
		error_print(0);
    	} else info_print(1);

	//READ
	asm volatile("csrrs %0, satp, x0" 
			: "=r"(satp_rd)
		);

	//Invalidate TLB before start
	asm volatile("sfence.vma");

	// Self-check
    	if (satp_rd != satp_val) {
		error_print(0);
    	} else info_print(1);

	//Disabling prefetch and timeout
	mmio_write(0x00080000, 0x00);

    	//Send handshake to SV
   	send_handshake_to_sv();

    	return 0;
}

