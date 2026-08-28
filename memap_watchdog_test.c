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


#define WATCHDOG_START_ADDR 0x00087000//CTRL addr
#define WATCHDOG_MID_VALID_ADDR 0x00087028//WDT reset width addr
#define WATCHDOG_MID_RESERVED_ADDR 0x000870F0
#define WATCHDOG_LAST_ADDR 0x00087FFC

int main(void)
{
        uint32_t read_data;
        

        //checking WDT sart address access
        mmio_write(WATCHDOG_START_ADDR,0xABCDE1F4 );
        read_data=mmio_read(WATCHDOG_START_ADDR);
        if(read_data==0x00001F4)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking WDT Mid valid address access
        mmio_write(WATCHDOG_MID_VALID_ADDR,0x12345678 );
        read_data=mmio_read(WATCHDOG_MID_VALID_ADDR);
        if(read_data==0x5678)
            info_print(read_data);
        else
            error_print(read_data);

        
        //Checking WDT Mid reserved address access
        mmio_write(WATCHDOG_MID_RESERVED_ADDR,0xABCDEF12 );
        read_data=mmio_read(WATCHDOG_MID_RESERVED_ADDR);
        if(read_data==0x0)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking WDT last address access
        mmio_write(WATCHDOG_LAST_ADDR,0xABCDEF12 );
        read_data=mmio_read(WATCHDOG_LAST_ADDR);
        if(read_data==0x0)
            info_print(read_data);
        else
            error_print(read_data);
        
        send_handshake_to_sv();
}



