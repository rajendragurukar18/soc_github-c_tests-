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

#define UART_START_ADDR 0x00083000
#define UART_MID_VALID_ADDR 0x00083020
#define UART_MID_RESERVED_ADDR 0x000830F0
#define UART_LAST_ADDR 0x00083FFC

int main(void)
{
        uint32_t read_data;

       // uart_init_default();
        //checking UART sart address access
        //uart_tx_byte(0xA5);
        //
       mmio_write(UART_BASE_ADDR+UART_LCR_ADDR,0x80 );
       read_data=mmio_read(UART_BASE_ADDR+UART_LCR_ADDR);
        if(read_data==0x80)
            info_print(read_data);
        else
            error_print(read_data);

       mmio_write(UART_BASE_ADDR+UART_DLL_ADDR,0x1B );
        read_data=mmio_read(UART_BASE_ADDR+UART_DLL_ADDR);
        if(read_data==0x1B)
            info_print(read_data);
        else
            error_print(read_data);

        
        mmio_write(UART_BASE_ADDR+UART_LCR_ADDR,0x03 );
       mmio_write(UART_BASE_ADDR+UART_FCR_ADDR,0x00 );
       mmio_write(UART_BASE_ADDR+UART_THR_ADDR,0xA5 );

       //mmio_write(UART_BASE_ADDR+UART_LCR_ADDR,0x03 );
       //mmio_write(UART_BASE_ADDR+UART_FCR_ADDR,0x00 );

       //mmio_write(UART_BASE_ADDR+0x120,0x5A );

       //mmio_write(UART_START_ADDR,0x0000001 );
        read_data=mmio_read(UART_BASE_ADDR+UART_THR_ADDR);
        if(read_data==0x000000)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking UART Mid valid address access
        
        

        //Checking UART Mid reserved address access
        mmio_write(UART_MID_RESERVED_ADDR,0xABCDEF12 );
        read_data=mmio_read(UART_MID_RESERVED_ADDR);
        if(read_data==0xABCDEF12)
            info_print(read_data);
        else
            error_print(read_data);

        //Checking UART last address access
        mmio_write(UART_LAST_ADDR,0x7EA );
        read_data=mmio_read(UART_LAST_ADDR);
        if(read_data==0x7EA)
            info_print(read_data);
        else
            error_print(read_data);
            

        send_handshake_to_sv();
}


