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


#define GPIO_START_ADDR 0x00086000//GPIO DIR
#define GPIO_MID_VALID_ADDR 0x00086050//PINMUX0
#define GPIO_MID_RESERVED_ADDR 0x000860F0
#define GPIO_LAST_ADDR 0x00086FFC

int main(void)
{
        uint32_t read_data;
        

        //checking GPIO sart address access
        mmio_write(GPIO_START_ADDR,0xABCDEF12 );
        read_data=mmio_read(GPIO_START_ADDR);
        if(read_data==0xABCDEF12)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking GPIO Mid valid address access
        mmio_write(GPIO_MID_VALID_ADDR,0x12345678 );
        read_data=mmio_read(GPIO_MID_VALID_ADDR);
        if(read_data==0x12345678)
            info_print(read_data);
        else
            error_print(read_data);

        
        //Checking GPIO Mid reserved address access
        mmio_write(GPIO_MID_RESERVED_ADDR,0xABCDEF12 );
        read_data=mmio_read(GPIO_MID_RESERVED_ADDR);
        if(read_data==0x0)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking GPIO last address access
        mmio_write(GPIO_LAST_ADDR,0xABCDEF12 );
        read_data=mmio_read(GPIO_LAST_ADDR);
        if(read_data==0x0)
            info_print(read_data);
        else
            error_print(read_data);
        
        send_handshake_to_sv();
}






