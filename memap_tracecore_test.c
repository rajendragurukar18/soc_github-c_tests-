//==============================================================================
//========================================================
// File        : memap_imem_test.c
//========================================================
// Company     : Kyros-Semi Pvt Ltd.
// Project     : Pinaka SoC Verification
// Description : Test to verify TraceCore memory access
// 
// Author      : Ganesh K S(ganesh.ks@kyros-semi.com)
// Created On  : 29-May-2026
//
// Copyright (c) 2026 Kyros-Semi Pvt Ltd
// Confidential Proprietary Information
//==============================================================================


#include "peripheral.h"


#define TRACECORE_START_ADDR 0x0008A000//CTRL
#define TRACECORE_MID_RESERVED_ADDR 0x0008A0F0
#define TRACECORE_LAST_ADDR 0x0008AFFC

int main(void)
{
        uint32_t read_data;
        

        //checking TraceCore sart address access
        mmio_write(TRACECORE_START_ADDR,0xABCDEFFF );
        read_data=mmio_read(TRACECORE_START_ADDR);
        if(read_data==0x00000001)
            info_print(read_data);
        else
            error_print(read_data);
        
        //Checking TraceCore Mid reserved address access
        mmio_write(TRACECORE_MID_RESERVED_ADDR,0x12345678 );
        read_data=mmio_read(TRACECORE_MID_RESERVED_ADDR);
        if(read_data==0x0)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking TraceCore last address access
        mmio_write(TRACECORE_LAST_ADDR,0xABCDEF12 );
        read_data=mmio_read(TRACECORE_LAST_ADDR);
        if(read_data==0x0)
            info_print(read_data);
        else
            error_print(read_data);
        
        send_handshake_to_sv();
}






