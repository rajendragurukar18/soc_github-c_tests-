#include "peripheral.h"

int main(void)
{
 uint32_t handshake_from_sv_to_c = 0;

    const uint8_t baud_tbl[] = {
        UART_BAUD_DIV_27,
        UART_BAUD_DIV_54,
        UART_BAUD_DIV_81,
        UART_BAUD_DIV_163
    };

    const uint8_t lcr_tbl[] = {
        UART_LCR_8BIT,
        UART_LCR_8BIT | UART_LCR_PARITY_EN | UART_LCR_EVEN_PAR,
        UART_LCR_8BIT | UART_LCR_PARITY_EN,
        UART_LCR_7BIT,
        UART_LCR_8BIT | UART_LCR_STOP2,
    };

    /* Deterministic "random-looking" TX/RX byte per combo -- must match
       SV tx_pat[]/rx_pat[] exactly, index-for-index */
    const uint8_t tx_pat[20] = {
        0x5A,0xC3,0x81,0x2F,0x96,
        0x0D,0xE7,0x44,0xB2,0x19,
        0x7C,0xA1,0x3E,0xF0,0x68,
        0x9B,0x25,0xD4,0x5E,0xC8
    };
    const uint8_t rx_pat[20] = {
        0xA5,0x3C,0x1E,0xD2,0x69,
        0xF0,0x18,0xBB,0x4D,0xE6,
        0x83,0x5E,0xC1,0x0F,0x97,
        0x64,0xDA,0x2B,0xA1,0x37
    };

    const int NB = (int)(sizeof(baud_tbl)/sizeof(baud_tbl[0]));
    const int NL = (int)(sizeof(lcr_tbl)/sizeof(lcr_tbl[0]));


      int idx = 0;   // move outside the loops, replaces "bi * NL + li"

	for (int bi = 0; bi < NB; bi++) {
    for (int li = 0; li < NL; li++) {

        uart_init(baud_tbl[bi], lcr_tbl[li], UART_FCR_FIFO_EN, UART_MDR_OSM_16X);

        /* ---------------- TX phase ---------------- */
        send_handshake_to_sv();
        while (handshake_from_sv_to_c == 0) {
            handshake_from_sv_to_c = wait_for_handshake_from_sv();
        }
        handshake_from_sv_to_c = 0;

        uart_tx_byte(tx_pat[idx]);
        uart_wait_temt();

        CHECK(1u, (uart_read_lsr() & UART_LSR_TEMT) ? 1u : 0u);
        CHECK(0u, uart_read_lsr() & (UART_LSR_OE | UART_LSR_PE |
                                      UART_LSR_FE | UART_LSR_BI));

        /* ---------------- RX phase ---------------- */
        send_handshake_to_sv();
        while (handshake_from_sv_to_c == 0) {
            handshake_from_sv_to_c = wait_for_handshake_from_sv();
        }
        handshake_from_sv_to_c = 0;

        uart_wait_dr();
        CHECK(1u, (uart_read_lsr() & UART_LSR_DR) ? 1u : 0u);

        uint8_t rx = uart_rx_byte();
        CHECK(rx_pat[idx], rx);
        info_print(rx);

        CHECK(0u, (uart_read_lsr() & UART_LSR_DR) ? 1u : 0u);
        CHECK(0u, uart_read_lsr() & (UART_LSR_OE | UART_LSR_FE | UART_LSR_BI));

        if (uart_read_lsr() & UART_LSR_PE) {
            (void)mmio_read(UART_BASE_ADDR + UART_LSR_ADDR);
            (void)mmio_read(UART_BASE_ADDR + UART_RBR_ADDR);
        }

        idx++;   // replaces recomputing bi*NL+li next iteration
    }
}

    send_handshake_to_sv();
}
