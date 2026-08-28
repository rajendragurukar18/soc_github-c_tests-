//==============================================================================
//========================================================
// File        : memap_imem_test.c
//========================================================
// Company     : Kyros-Semi Pvt Ltd.
// Project     : Pinaka SoC Verification
// Description : Test to verify Trace IP memory access
// 
// Author      : Ganesh K S(ganesh.ks@kyros-semi.com)
// Created On  : 29-May-2026
//
// Copyright (c) 2026 Kyros-Semi Pvt Ltd
// Confidential Proprietary Information
//==============================================================================


#include "peripheral.h"


#define TRACEIP_START_ADDR 0x00088000//block sel reg
#define TRACEIP_MID_VALID_ADDR 0x00088014//window time reg
#define TRACEIP_MID_RESERVED_ADDR 0x000880F0
#define TRACEIP_LAST_ADDR 0x00088FFC

int main(void)
{
        uint32_t read_data;
        

        //checking TraceIP sart address access
        mmio_write(TRACEIP_START_ADDR,0xABCDEFFF );
        read_data=mmio_read(TRACEIP_START_ADDR);
        if(read_data==0x00000007)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking TraceIP Mid valid address access
        mmio_write(TRACEIP_MID_VALID_ADDR,0x12345678 );
        read_data=mmio_read(TRACEIP_MID_VALID_ADDR);
        if(read_data==0x12345678)
            info_print(read_data);
        else
            error_print(read_data);

        
        //Checking TraceIP Mid reserved address access
        mmio_write(TRACEIP_MID_RESERVED_ADDR,0xABCD1234 );
        read_data=mmio_read(TRACEIP_MID_RESERVED_ADDR);
        if(read_data==0x0)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking TraceIP last address access
        mmio_write(TRACEIP_LAST_ADDR,0x1234ABCD );
        read_data=mmio_read(TRACEIP_LAST_ADDR);
        if(read_data==0x0)
            info_print(read_data);
        else
            error_print(read_data);
        
        send_handshake_to_sv();
}





