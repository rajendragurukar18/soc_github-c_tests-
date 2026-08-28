#include "peripheral.h"

int main(void)
{
    uint32_t lcr;
    uint32_t lsr;
    uint32_t fcr;
    uint32_t mdr;
    uint32_t dll;
    uint32_t dlh;


  /* // -- LCR: 8N1 -- 
    uart_init(UART_BAUD_DIV_27, UART_LCR_8BIT,
              UART_FCR_FIFO_EN, UART_MDR_OSM_16X);
    lcr = uart_read_lcr();
	info_print(lcr); 
 
    // LCR[1:0]=3 (8-bit) 
    CHECK(3u, lcr & 0x03u);
 
    // LCR.PARITY_EN=0 
    CHECK(0u, (lcr & UART_LCR_PARITY_EN) ? 1u : 0u);
 
    // LCR.STOP2=0 
    CHECK(0u, (lcr & UART_LCR_STOP2) ? 1u : 0u);
 
    // -- LCR: 7E1 -- 
    uart_init(UART_BAUD_DIV_27,
              UART_LCR_7BIT | UART_LCR_PARITY_EN | UART_LCR_EVEN_PAR,
              UART_FCR_FIFO_EN, UART_MDR_OSM_16X);
    lcr = uart_read_lcr();
 
    // LCR[1:0]=2 (7-bit) 
    CHECK(2u, lcr & 0x03u);
 
    // LCR.PARITY_EN=1 
    CHECK(1u, (lcr & UART_LCR_PARITY_EN) ? 1u : 0u);
 
    // LCR.EVEN_PAR=1 
    CHECK(1u, (lcr & UART_LCR_EVEN_PAR) ? 1u : 0u);
 
    // -- DLL/DLH: divisor=27 -- 
    uart_init(UART_BAUD_DIV_27, UART_LCR_8BIT,
              UART_FCR_FIFO_EN, UART_MDR_OSM_16X);
 
    CHECK(UART_BAUD_DIV_27 & 0xFFu, uart_read_dll());
    CHECK(UART_BAUD_DIV_27 >> 8,    uart_read_dlh());
 
    // -- DLL/DLH: divisor=326 -- 
    uart_init(UART_BAUD_DIV_326, UART_LCR_8BIT,
              UART_FCR_FIFO_EN, UART_MDR_OSM_16X);
 
    CHECK(UART_BAUD_DIV_326 & 0xFFu, uart_read_dll());
    CHECK(UART_BAUD_DIV_326 >> 8,    uart_read_dlh());
 
    // -- MDR: OSM_16X=0 -- 
    uart_init(UART_BAUD_DIV_27, UART_LCR_8BIT,
              UART_FCR_FIFO_EN, UART_MDR_OSM_16X);
    CHECK(UART_MDR_OSM_16X,
          mmio_read(UART_BASE_ADDR + UART_MDR_ADDR));
 
    // -- FCR: THRE=1 and TX_FULL=0 after enable -- 
    lsr = uart_read_lsr();
    CHECK(1u, (lsr & UART_LSR_THRE)    ? 1u : 0u);
    CHECK(0u, (lsr & UART_LSR_TX_FULL) ? 1u : 0u);
 
    // -- THR write: uart_tx_byte calls info_print(0xA5) before THR write -- 
    // SV checker expects 0xA5 on TXD; slave decode sends to checker       
    uart_tx_byte(0xA5u);
    uart_wait_temt();
 
    // TEMT=1 after TX 
    lsr = uart_read_lsr();
    CHECK(1u, (lsr & UART_LSR_TEMT) ? 1u : 0u);
 
    // THRE=1 after TEMT 
    CHECK(1u, (lsr & UART_LSR_THRE) ? 1u : 0u);*/


 uart_init(UART_BAUD_DIV_27, UART_LCR_8BIT + UART_LCR_PARITY_EN,
              UART_FCR_FIFO_EN, UART_MDR_OSM_13X);
    	lcr = uart_read_lcr();
	info_print(lcr); 

	mdr = uart_read_mdr();
	info_print(mdr);

	dll = uart_read_dll();
	info_print(dll);

	dlh = uart_read_dlh();
	info_print(dlh); 

	lsr = uart_read_lsr();
	info_print(lsr); 

 	uart_tx_byte(0xA5u);
    	uart_wait_temt();
 
    // TEMT=1 after TX 
    lsr = uart_read_lsr();
    CHECK(1u, (lsr & UART_LSR_TEMT) ? 1u : 0u);

       send_handshake_to_sv();
  
}
