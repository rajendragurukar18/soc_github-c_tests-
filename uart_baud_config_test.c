 #include "peripheral.h"
 
int main(void)
{
  uint32_t handshake_from_sv_to_c = 0;

 const uint32_t divs[] = {
    UART_BAUD_DIV_27,
    UART_BAUD_DIV_81,
    UART_BAUD_DIV_326
};
const int N = (int)(sizeof(divs) / sizeof(divs[0]));

/* RX bytes SV will send, one per divisor -- must match SV rx_bytes[] */
const uint8_t rx_bytes[] = { 0x5A, 0x3C, 0xE1 };

for (int i = 0; i < N; i++) {
    uart_init(divs[i], UART_LCR_8BIT,
               UART_FCR_FIFO_EN, UART_MDR_OSM_16X);

    /* ---------------- TX phase ---------------- */
    send_handshake_to_sv();
    while (handshake_from_sv_to_c == 0) {
        handshake_from_sv_to_c = wait_for_handshake_from_sv();
    }
    handshake_from_sv_to_c = 0;

    /* DLL readback */
    CHECK(divs[i] & 0xFFu, uart_read_dll());

    /* DLH readback */
    CHECK(divs[i] >> 8, uart_read_dlh());

    /* TX 0x55 ~W info_print(0x55) before THR write for SV checker */
    uart_tx_byte(0x55u);
    uart_wait_temt();

    /* TEMT=1 after TX */
    CHECK(1u, (uart_read_lsr() & UART_LSR_TEMT) ? 1u : 0u);

    /* no error flags */
    CHECK(0u, uart_read_lsr() & (UART_LSR_OE | UART_LSR_PE |
                                  UART_LSR_FE | UART_LSR_BI));

    /* ---------------- RX phase ---------------- */
    send_handshake_to_sv();
    while (handshake_from_sv_to_c == 0) {
        handshake_from_sv_to_c = wait_for_handshake_from_sv();
    }
    handshake_from_sv_to_c = 0;

    /* SV drives rx_bytes[i] on RXD at this baud; wait for DR */
    uart_wait_dr();

    /* DR=1 expected */
    CHECK(1u, (uart_read_lsr() & UART_LSR_DR) ? 1u : 0u);

    /* data content check */
    uint32_t rx_data = uart_rx_byte();
    CHECK(rx_bytes[i], rx_data);
    info_print(rx_data);

    /* DR=0 after read (FIFO empty) */
    CHECK(0u, (uart_read_lsr() & UART_LSR_DR) ? 1u : 0u);

    /* no error flags on clean byte */
    CHECK(0u, uart_read_lsr() & (UART_LSR_OE | UART_LSR_PE |
                                  UART_LSR_FE | UART_LSR_BI));
}

send_handshake_to_sv();
}
