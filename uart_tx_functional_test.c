#include "peripheral.h"
#include <stdint.h>


int main(void)
{
     
    uart_init_default();
 	
	CHECK(1, (uart_read_lsr() & UART_LSR_TX_FULL) ? 1 : 0);

    /* -- 1. Single byte -------------------------------------------- */
    uart_tx_byte(0xA5);
    uart_wait_temt();

    /* -- 2. All-byte sweep 0x00 – 0xFF ---------------------------- */
    uint32_t errors = 0;
    for (int b = 0; b <= 0xFF; b++) {
        uart_tx_byte((uint8_t)b);
        if (!(uart_read_lsr() & UART_LSR_TEMT)) errors++;
    }
        uart_wait_temt();
    CHECK(1, (uart_read_lsr() & UART_LSR_TEMT) ? 1 : 0);
    CHECK(1, (uart_read_lsr() & UART_LSR_THRE) ? 1 : 0);

	

    /* -- 3. Back-to-back burst (8 bytes) -------------------------- */
    const uint8_t burst[] = {0x01,0x23,0x45,0x67,0x89,0xAB,0xCD,0xEF};
    for (int i = 0; i < (int)sizeof(burst); i++){
        uart_tx_byte(burst[i]); }  /* each call polls TX_FULL */
   	 uart_wait_temt();
	CHECK(1u, (uart_read_lsr() & UART_LSR_TEMT) ? 1u : 0u);
    
    /* -- 4. TX_FULL assert then de-assert ------------------------- */
    uint32_t full_seen = 0;
    for (int i = 30; i < 64; i++) {
        mmio_write(UART_BASE_ADDR + UART_THR_ADDR, (uint32_t)(i & 0xFF));
        if ((uart_read_lsr() & UART_LSR_TX_FULL)==0) { full_seen = 1; break; }
    }
	CHECK(1u, full_seen);
    uart_wait_temt();
	CHECK(1u, (uart_read_lsr() & UART_LSR_TX_FULL) ? 1u : 0u);

	// error flag
	CHECK(0u, uart_read_lsr() & (UART_LSR_OE | UART_LSR_PE |
                                  UART_LSR_FE | UART_LSR_BI));
  
    /* -- No error flags at end ------------------------------------- */
       send_handshake_to_sv();
 
}
