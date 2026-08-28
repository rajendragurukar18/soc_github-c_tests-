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


#define CLKRST_START_ADDR 0x00081000//CTRL addr
#define CLKRST_MID_VALID_ADDR 0x00081004//MMU CTRL
#define CLKRST_MID_RESERVED_ADDR 0x000810F0
#define CLKRST_LAST_ADDR 0x00081FFC

int main(void)
{
        uint32_t read_data;
        

        //checking CLK/RST controller sart address access
        mmio_write(CLKRST_START_ADDR,0xABCDEFF7 );
        read_data=mmio_read(CLKRST_START_ADDR);
        if(read_data==0x80000007)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking CLK/RST controller Mid valid address access
        mmio_write(CLKRST_MID_VALID_ADDR,0x12345678 );
        read_data=mmio_read(CLKRST_MID_VALID_ADDR);
        if(read_data==0x00000008)
            info_print(read_data);
        else
            error_print(read_data);

        
        //Checking CLK/RST controller Mid reserved address access
        mmio_write(CLKRST_MID_RESERVED_ADDR,0xABCDEF12 );
        read_data=mmio_read(CLKRST_MID_RESERVED_ADDR);
        if(read_data==0x0)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking CLK/RST controller last address access
        mmio_write(CLKRST_LAST_ADDR,0xABCDEF12 );
        read_data=mmio_read(CLKRST_LAST_ADDR);
        if(read_data==0x0)
            info_print(read_data);
        else
            error_print(read_data);
        
        send_handshake_to_sv();
}





