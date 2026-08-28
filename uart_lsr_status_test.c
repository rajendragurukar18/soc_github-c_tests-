#include "peripheral.h"
#include <stdint.h>

int main(void)
{
 uint32_t handshake_from_sv_to_c = 0;

uart_init_default();
    uart_wait_temt();
 
    /* -- 1. Baseline -- */
    CHECK(1u, (uart_read_lsr() & UART_LSR_TX_FULL) ? 1u : 0u);
    CHECK(1u, (uart_read_lsr() & UART_LSR_THRE)    ? 1u : 0u);
    CHECK(1u, (uart_read_lsr() & UART_LSR_TEMT)    ? 1u : 0u);
    CHECK(0u, (uart_read_lsr() & UART_LSR_DR)      ? 1u : 0u);
 
    /* -- 2. Single TX: info_print(0x5A) inside uart_tx_byte -- */
    uart_tx_byte(0x5Au);
    uart_wait_temt();
 
    CHECK(1u, (uart_read_lsr() & UART_LSR_TEMT) ? 1u : 0u);
    CHECK(1u, (uart_read_lsr() & UART_LSR_THRE) ? 1u : 0u);
 
    /* -- 3. TX_FULL lifecycle -- */
    {
        uint32_t full_seen = 0u;
        int i;
        for (i = 0; i < 64; i++) {
            mmio_write(UART_BASE_ADDR + UART_THR_ADDR, (uint32_t)(i & 0xFFu));
            if (uart_read_lsr() & UART_LSR_TX_FULL) { full_seen = 1u; break; }
        }
        CHECK(1u, full_seen);
        uart_wait_temt();
        CHECK(1u, (uart_read_lsr() & UART_LSR_TX_FULL) ? 1u : 0u);
    }
    send_handshake_to_sv();
	while (handshake_from_sv_to_c == 0)
    {
        handshake_from_sv_to_c = wait_for_handshake_from_sv();
    }
 
    /* -- 4. DR lifecycle: SV slave drives RXD -- */
    CHECK(0u, (uart_read_lsr() & UART_LSR_DR) ? 1u : 0u);
 
    uart_wait_dr();
    CHECK(1u, (uart_read_lsr() & UART_LSR_DR) ? 1u : 0u);
 
    (void)mmio_read(UART_BASE_ADDR + UART_RBR_ADDR);
    CHECK(0u, (uart_read_lsr() & UART_LSR_DR) ? 1u : 0u);
    send_handshake_to_sv();
 
}
