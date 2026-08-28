#include "peripheral.h"
 
int main(void)
{
    uint32_t handshake_from_sv_to_c = 0;

   const uint8_t burst[] = {
    0x01, 0x23, 0x02, 0x03, 
    0x39, 0x2B, 0x1D, 0x0A, 0x1F
    };

/* RX byte SV will send per LCR config -- must match SV rx_bytes[] */
const uint8_t rx_bytes[] = {
    0x11, 0x22, 0x33, 0x44, 0x55,
    0x66, 0x77, 0x88, 0x99
};

for (int j = 0; j < (int)(sizeof(burst)/sizeof(burst[0])); j++) {

    uart_init(UART_BAUD_DIV_27, burst[j], UART_FCR_FIFO_EN, UART_MDR_OSM_16X);
    uint32_t lcr = uart_read_lcr();
    info_print(lcr);

    /* ---------------- TX phase ---------------- */
    send_handshake_to_sv();
    while (handshake_from_sv_to_c == 0) {
        handshake_from_sv_to_c = wait_for_handshake_from_sv();
    }
    handshake_from_sv_to_c = 0;

    /* TX 0x55,0x45 in this frame format -- SV checker verifies on TXD */
    uart_tx_byte(0x55u);
    uart_tx_byte(0x45u);
   // mmio_write(UART_BASE_ADDR + UART_LCR_ADDR, burst[j] & ~UART_LCR_BREAK_DIS);
    uart_wait_temt();

    /* TEMT=1 after TX */
    CHECK(1u, (uart_read_lsr() & UART_LSR_TEMT) ? 1u : 0u);

    /* ---------------- RX phase ---------------- */
    send_handshake_to_sv();
    while (handshake_from_sv_to_c == 0) {
        handshake_from_sv_to_c = wait_for_handshake_from_sv();
    }
    handshake_from_sv_to_c = 0;

    /* SV drives rx_bytes[j] with correct parity/stop for this LCR; wait for DR */
    uart_wait_dr();

    /* DR=1 expected */
    CHECK(1u, (uart_read_lsr() & UART_LSR_DR) ? 1u : 0u);

    /* data content check */
    uint32_t rx_data = uart_rx_byte();
    CHECK(rx_bytes[j], rx_data);
    info_print(rx_data);

    /* DR=0 after read (FIFO empty) */
    CHECK(0u, (uart_read_lsr() & UART_LSR_DR) ? 1u : 0u);

    /* clean frame -- no PE/FE/OE/BI for this LCR config */
    CHECK(0u, uart_read_lsr() & (UART_LSR_OE | UART_LSR_PE |
                                  UART_LSR_FE | UART_LSR_BI));
}

send_handshake_to_sv();

}
