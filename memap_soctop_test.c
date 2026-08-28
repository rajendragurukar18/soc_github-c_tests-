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


#define SOCTOPREG_START_ADDR 0x00080000//CTRL addr
#define SOCTOPREG_MID_VALID_ADDR 0x00080004//MMU CTRL
#define SOCTOPREG_MID_RESERVED_ADDR 0x000800F0
#define SOCTOPREG_LAST_ADDR 0x00080FFC

int main(void)
{
        uint32_t read_data;
        

        //checking SOC TOP sart address access
        mmio_write(SOCTOPREG_START_ADDR,0xABCDE1F1 );
        read_data=mmio_read(SOCTOPREG_START_ADDR);
        if(read_data==0x00000001)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking SOC top Mid valid address access
        mmio_write(SOCTOPREG_MID_VALID_ADDR,0x12345678 );
        read_data=mmio_read(SOCTOPREG_MID_VALID_ADDR);
        if(read_data==0x00000001)
            info_print(read_data);
        else
            error_print(read_data);

        
        //Checking SOC top Mid reserved address access
        mmio_write(SOCTOPREG_MID_RESERVED_ADDR,0xABCDEF12 );
        read_data=mmio_read(SOCTOPREG_MID_RESERVED_ADDR);
        if(read_data==0x0)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking SOC top last address access
        mmio_write(SOCTOPREG_LAST_ADDR,0xABCDEF12 );
        read_data=mmio_read(SOCTOPREG_LAST_ADDR);
        if(read_data==0x0)
            info_print(read_data);
        else
            error_print(read_data);
        
        send_handshake_to_sv();
}




