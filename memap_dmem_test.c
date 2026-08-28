//==============================================================================
//========================================================
// File        : memap_imem_test.c
//========================================================
// Company     : Kyros-Semi Pvt Ltd.
// Project     : Pinaka SoC Verification
// Description : Test to verify instrucion memory access
// 
// Author      : Ganesh K S(ganesh.ks@kyros-semi.com)
// Created On  : 29-May-2026
//
// Copyright (c) 2026 Kyros-Semi Pvt Ltd
// Confidential Proprietary Information
//==============================================================================


#include "peripheral.h"

#define DMEM_START_ADDR 0x00010000
#define DMEM_MID_ADDR 0x00010FF0
#define DMEM_END_ADDR 0x0001FFFC
#define DRAM_START_ADDR 0x00020000

int main(void)
{
        uint32_t read_data;
        //checking DMEM sart address access
        mmio_write(DMEM_START_ADDR,0x50000001 );
        read_data=mmio_read(DMEM_START_ADDR);
        if(read_data==0x50000001)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking DMEM Mid address access
        mmio_write(DMEM_MID_ADDR,0x12345678 );
        read_data=mmio_read(DMEM_MID_ADDR);
        if(read_data==0x12345678)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking DMEM Last address access
        mmio_write(DMEM_END_ADDR,0xABCDEF12 );
        read_data=mmio_read(DMEM_END_ADDR);
        if(read_data==0xABCDEF12)
            error_print(read_data);
        else
            error_print(read_data);

       // //Checking DMEM invalid addr/DRAM start address
       // mmio_write(DRAM_START_ADDR,0x65432112 );
       // read_data=mmio_read(DRAM_START_ADDR);
       // if(read_data!=0x65432112)
       //     sim_printf(read_data);
        send_handshake_to_sv();
}
