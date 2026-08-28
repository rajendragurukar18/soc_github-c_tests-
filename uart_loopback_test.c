#include "peripheral.h"

int main(void)
{
 uint32_t handshake_from_sv_to_c = 0;

    /* ---------------- 1. 8N1 all-byte sweep ---------------- */
    uart_init(UART_BAUD_DIV_27, UART_LCR_8BIT, UART_FCR_FIFO_EN, UART_MDR_OSM_16X);

    send_handshake_to_sv();
    while (handshake_from_sv_to_c == 0) {
        handshake_from_sv_to_c = wait_for_handshake_from_sv();
    }
    handshake_from_sv_to_c = 0;

    for (int b = 0; b <= 0xFF; b++) {
        uart_tx_byte((uint8_t)b);
        uint8_t data = uart_rx_byte();
        CHECK(b, data);
    }
    uart_wait_temt();
    CHECK(1u, (uart_read_lsr() & UART_LSR_TEMT) ? 1u : 0u);

    /* ---------------- 2. 7E1 pattern ---------------- */
    uart_init(UART_BAUD_DIV_27,
               UART_LCR_7BIT | UART_LCR_PARITY_EN | UART_LCR_EVEN_PAR,
               UART_FCR_FIFO_EN, UART_MDR_OSM_16X);

    send_handshake_to_sv();
    while (handshake_from_sv_to_c == 0) {
        handshake_from_sv_to_c = wait_for_handshake_from_sv();
    }
    handshake_from_sv_to_c = 0;

    const uint8_t pat7e1[] = {0x00u,0x55u,0x2Au,0x7Fu,0x01u};
    for (int i = 0; i < (int)sizeof(pat7e1); i++) {
        uart_tx_byte(pat7e1[i]);
        uint8_t data1 = uart_rx_byte();
        CHECK(pat7e1[i], data1);
    }
    uart_wait_temt();
    CHECK(1u, (uart_read_lsr() & UART_LSR_TEMT) ? 1u : 0u);

    /* ---------------- 3. 8N2 pattern ---------------- */
    uart_init(UART_BAUD_DIV_27, UART_LCR_8BIT | UART_LCR_STOP2,
               UART_FCR_FIFO_EN, UART_MDR_OSM_16X);

    send_handshake_to_sv();
    while (handshake_from_sv_to_c == 0) {
        handshake_from_sv_to_c = wait_for_handshake_from_sv();
    }
    handshake_from_sv_to_c = 0;

    const uint8_t pat8n2[] = {0xA5u,0x5Au,0xFFu,0x00u,0xF0u,0x0Fu};
    uint32_t err8n2 = 0;
    for (int i = 0; i < (int)sizeof(pat8n2); i++) {
        uart_tx_byte(pat8n2[i]);
        uint8_t data2 = uart_rx_byte();
        CHECK(pat8n2[i], data2);
    }
    uart_wait_temt();
    CHECK(1u, (uart_read_lsr() & UART_LSR_TEMT) ? 1u : 0u);

    /* ---------------- 4. Multi-baud sweep ---------------- */
    const uint32_t bauds[] = {UART_BAUD_DIV_27, UART_BAUD_DIV_54, UART_BAUD_DIV_326};
    const uint8_t  bpat[]  = {0x55u,0xAAu,0xF0u,0x0Fu};
    uint32_t baud_err = 0;

    for (int bi = 0; bi < (int)(sizeof(bauds)/sizeof(bauds[0])); bi++) {
        uart_init(bauds[bi], UART_LCR_8BIT, UART_FCR_FIFO_EN, UART_MDR_OSM_16X);

        /* handshake per baud sub-iteration so SV retunes decode rate */
        send_handshake_to_sv();
        while (handshake_from_sv_to_c == 0) {
            handshake_from_sv_to_c = wait_for_handshake_from_sv();
        }
        handshake_from_sv_to_c = 0;

        for (int pi = 0; pi < (int)sizeof(bpat); pi++) {
            uart_tx_byte(bpat[pi]);
            uint8_t data3 = uart_rx_byte();
            CHECK(bpat[pi], data3);
        }
    }
    uart_wait_temt();
    CHECK(1u, (uart_read_lsr() & UART_LSR_TEMT) ? 1u : 0u);

    CHECK(0u, uart_read_lsr() & (UART_LSR_OE | UART_LSR_PE |
                                  UART_LSR_FE | UART_LSR_BI));

    send_handshake_to_sv();

}
