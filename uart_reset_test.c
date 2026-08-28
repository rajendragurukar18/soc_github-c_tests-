#include "peripheral.h"

int main(void)
{
    uint32_t lsr = uart_read_lsr();
    uint8_t lcr = uart_read_lcr();
 	info_print(lsr);
	
    /* THRE expected=1 */
    if ((lsr & UART_LSR_THRE) != 0) info_print(1u);
    else                             error_print(0u);
 
    /* TEMT expected=1 */
    if ((lsr & UART_LSR_TEMT) != 0) info_print(1u);
    else                             error_print(0u);
 
    /* TX_FULL expected=0 */
    if ((lsr & UART_LSR_TX_FULL) != 0) info_print(1u);
    else                                error_print(0u);
 
    /* DR expected=0 */
    if ((lsr & UART_LSR_DR) == 0) info_print(0u);
    else                           error_print(1u);
 
    /* OE expected=0 */
    if ((lsr & UART_LSR_OE) == 0) info_print(0u);
    else                           error_print(1u);
 
    /* PE expected=0 */
    if ((lsr & UART_LSR_PE) == 0) info_print(0u);
    else                           error_print(1u);
 
    /* FE expected=0 */
    if ((lsr & UART_LSR_FE) == 0) info_print(0u);
    else                           error_print(1u);
 
    /* BI expected=0 */
    if ((lsr & UART_LSR_BI) == 0) info_print(0u);
    else                           error_print(1u);
 
    /* LCR expected=0x00 */
    CHECK(0x00u, lcr);
 
    send_handshake_to_sv();

}
