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


#define ANALOG_START_ADDR 0x00082000//PLL config reg
#define ANALOG_MID_VALID_ADDR 0x00082008//ADC cfg1 reg 
#define ANALOG_MID_RESERVED_ADDR 0x000820F0
#define ANALOG_LAST_ADDR 0x00082FFC

int main(void)
{
        uint32_t read_data;
        

        //checking Analog/PLL sart address access
        mmio_write(ANALOG_START_ADDR,0xABCDEF12 );
        read_data=mmio_read(ANALOG_START_ADDR);
        if(read_data==0x00000012)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking Analog/PLL Mid valid address access
        mmio_write(ANALOG_MID_VALID_ADDR,0x12345678 );
        read_data=mmio_read(ANALOG_MID_VALID_ADDR);
        if(read_data==0x12345678)
            info_print(read_data);
        else
            error_print(read_data);

        
        //Checking ANALOG/PLL Mid reserved address access
        mmio_write(ANALOG_MID_RESERVED_ADDR,0xABCDEF12 );
        read_data=mmio_read(ANALOG_MID_RESERVED_ADDR);
        if(read_data==0x0)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking Analog/PLL last address access
        mmio_write(ANALOG_LAST_ADDR,0xABCDEF12 );
        read_data=mmio_read(ANALOG_LAST_ADDR);
        if(read_data==0x0)
            info_print(read_data);
        else
            error_print(read_data);
        
        send_handshake_to_sv();
}





