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

#define I2C_START_ADDR 0x00084000
#define I2C_MID_VALID_ADDR 0x00084008
#define I2C_MID_RESERVED_ADDR 0x000840F0
#define I2C_LAST_ADDR 0x00084FFF

int main(void)
{
        uint32_t read_data;
        //checking I2C sart address access
        mmio_write(I2C_START_ADDR,0x0000001 );
        read_data=mmio_read(I2C_START_ADDR);
        if(read_data==0x0000000)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking I2C Mid valid address access
        mmio_write(I2C_MID_VALID_ADDR,0x12345678 );
        read_data=mmio_read(I2C_MID_VALID_ADDR);
        if(read_data==0x12345678)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking I2C Mid reserved address access
        mmio_write(I2C_MID_RESERVED_ADDR,0xABCDEF12 );
        read_data=mmio_read(I2C_MID_RESERVED_ADDR);
        if(read_data==0x0)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking I2C last address access
        mmio_write(I2C_LAST_ADDR,0xABCDEF12 );
        read_data=mmio_read(I2C_LAST_ADDR);
        if(read_data==0x0)
            info_print(read_data);
        else
            error_print(read_data);

       // //Checking DMEM invalid addr/DRAM start address
       // mmio_write(DRAM_START_ADDR,0x65432112 );
       // read_data=mmio_read(DRAM_START_ADDR);
       // if(read_data!=0x65432112)
       //     sim_printf(read_data);
        send_handshake_to_sv();
}

