//==============================================================================
//========================================================
// File        : memap_imem_test.c
//========================================================
// Company     : Kyros-Semi Pvt Ltd.
// Project     : Pinaka SoC Verification
// Description : Test to verify MMR memory access
// 
// Author      : Ganesh K S(ganesh.ks@kyros-semi.com)
// Created On  : 29-May-2026
//
// Copyright (c) 2026 Kyros-Semi Pvt Ltd
// Confidential Proprietary Information
//==============================================================================


#include "peripheral.h"


#define MMR_START_ADDR 0x00089000//so cfg
#define MMR_MID_VALID_ADDR 0x00089110//soc_int_ctl[15]
#define MMR_MID_RESERVED_ADDR 0x000892F0
#define MMR_LAST_ADDR 0x00089FFC

int main(void)
{
        uint32_t read_data;
        

        //checking MMR sart address access
        mmio_write(MMR_START_ADDR,0xABCDEFFF );
        read_data=mmio_read(MMR_START_ADDR);
        if(read_data!=0xABCDEFFF)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking MMR Mid valid address access
        mmio_write(MMR_MID_VALID_ADDR,0x12345678 );
        read_data=mmio_read(MMR_MID_VALID_ADDR);
        if(read_data==0x12345678)
            info_print(read_data);
        else
            error_print(read_data);

        
        //Checking MMR Mid reserved address access
        mmio_write(MMR_MID_RESERVED_ADDR,0xABCD1234 );
        read_data=mmio_read(MMR_MID_RESERVED_ADDR);
        if(read_data==0x0)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking MMR last address access
        mmio_write(MMR_LAST_ADDR,0x1234ABCD );
        read_data=mmio_read(MMR_LAST_ADDR);
        if(read_data==0x0)
            info_print(read_data);
        else
            error_print(read_data);
        
        send_handshake_to_sv();
}






