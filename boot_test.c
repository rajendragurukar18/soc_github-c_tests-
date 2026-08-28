#include <stdint.h>
#include "peripheral.h"

#define BOOT_PASS_ADDR  0x0001FFE0
#define BOOT_PASS_SIG   0x11115555
#define BOOT_FAIL_SIG   0xFA11FA11
#define TEST_START  0x00001111
#define BOOT_PASS  0x11115555
#define TEST_PASS  0xAAAA1111
#define BOOT_FAIL  0xFFFF1111



int main(void)
{
   // uint32_t handshake = 0;
    uint32_t rd;

    
    
    // Write Test Patterns
    

    REG32(0x0001FFC0) = 0x00000000;
    REG32(0x0001FFC4) = 0xFFFFFFFF;
    REG32(0x0001FFCC) = 0x55555555;
    REG32(0x0001FFD0) = 0x12345678;
    REG32(0x0001FFD4) = 0x87654321;
    REG32(0x0001FFDC) = 0x5A5AA5A5;

   info_print(TEST_START);

    //-------------------------------------------------------
    // Readback Compare
    //-------------------------------------------------------

    rd = REG32(0x0001FFC0);
    if(rd != 0x00000000)
        goto fail0;

    rd = REG32(0x0001FFC4);
    if(rd != 0xFFFFFFFF)
        goto fail1;

    
    rd = REG32(0x0001FFCC);
    if(rd != 0x55555555)
        goto fail2;

    rd = REG32(0x0001FFD0);
    if(rd != 0x12345678)
        goto fail3;

    rd = REG32(0x0001FFD4);
    if(rd != 0x87654321)
        goto fail4;

    

    rd = REG32(0x0001FFDC);
    if(rd != 0x5A5AA5A5)
        goto fail5;

    
    // PASS
    

   info_print(TEST_PASS);

    REG32(BOOT_PASS_ADDR) = BOOT_PASS_SIG;

// Read back PASS signature
rd = REG32(BOOT_PASS_ADDR);

if (rd != BOOT_PASS_SIG)
    goto fail;
    
    //info_print(9999);
info_print(BOOT_PASS);
    send_handshake_to_sv();

    while(1);

   
    // FAIL HANDLERS
   

fail0:
    error_print(2000);
    error_print(0);
    goto fail;

fail1:
    error_print(2000);
    error_print(1);
    goto fail;

fail2:
    error_print(2000);
    error_print(2);
    goto fail;

fail3:
    error_print(2000);
    error_print(3);
    goto fail;

fail4:
    error_print(2000);
    error_print(4);
    goto fail;

fail5:
    error_print(2000);
    error_print(5);
    goto fail;


fail:

    REG32(BOOT_PASS_ADDR) = BOOT_FAIL_SIG;
info_print(BOOT_FAIL);
    send_handshake_to_sv();

    while(1);

    return 0;

    volatile uint32_t i;

while (1)
{
    for (i = 0; i < 1000000000; i++)
    {
        asm volatile("nop");
    }
}

}


