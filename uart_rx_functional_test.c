#include "peripheral.h"
#include <stdint.h>

int main(void)
{
    uint32_t handshake_from_sv_to_c = 0;
    uint32_t rx_data;
    uint32_t rx_err  = 0;
    uint32_t rx_ok   = 0;
    uint32_t lsr_val;
    int      i;
 
    // -- Initialise UART1 ----------------------------------------------------
    uart_init_default();
    send_handshake_to_sv();

 
        while (handshake_from_sv_to_c == 0)
    {
        handshake_from_sv_to_c = wait_for_handshake_from_sv();
    }
 
    // Test 1 : Single byte receive
    rx_data = uart_rx_byte();               // read RBR
	info_print(rx_data);
 
    if (rx_data == 0xA5u)
        rx_ok++;
    else
        rx_err++;
 
    // Test 2 : Multi-byte receive fixed payload
        {
        const uint8_t payload[] = {
            0xA5u, 0xB5u, 0xC5u, 0xD5u, 0xE5u,
            0xF5u, 0x12u, 0x34u, 0x56u, 0x78u
        };
        uint32_t multi_err = 0;
 
        for (i = 0; i < (int)(sizeof(payload)); i++)
        {
            rx_data = uart_rx_byte();       // read RBR
	info_print(rx_data);
 
            if (rx_data != payload[i])
                multi_err++;
            else
                rx_ok++;
        }
 
        rx_err += multi_err;
    }
 
    // Test 3 : Boundary values receive
    // SV slave model drives 0x00 and 0xFF (all-zeros and all-ones)
    {
        // receive 0x00
        rx_data = uart_rx_byte();
	info_print(rx_data);
        if (rx_data == 0x00u) rx_ok++; else rx_err++;
 
        // receive 0xFF
        rx_data = uart_rx_byte();
        if (rx_data == 0xFFu) rx_ok++; else rx_err++;
    }
 
    // Test 4 : Walking-one pattern receive
    // SV slave model drives 8 bytes: 0x01 0x02 0x04 0x08
    //                                0x10 0x20 0x40 0x80
    {
        const uint8_t walk1[] = {
            0x01u, 0x02u, 0x04u, 0x08u,
            0x10u, 0x20u, 0x40u, 0x80u
        };
        uint32_t walk_err = 0;
 
        for (i = 0; i < (int)(sizeof(walk1)); i++)
        {
            rx_data = uart_rx_byte();
	info_print(rx_data);
            if (rx_data != walk1[i]) walk_err++; else rx_ok++;
        }
 
        rx_err += walk_err;
    }
 
    // Test 5 : Alternating pattern receive
    // SV slave model drives 0xAA and 0x55
    {
        rx_data = uart_rx_byte();
	info_print(rx_data);
        if (rx_data == 0xAAu) rx_ok++; else rx_err++;
 
        rx_data = uart_rx_byte();
	info_print(rx_data);
        if (rx_data == 0x55u) rx_ok++; else rx_err++;
    }
 
    // Test 6 : Verify no error flags set after clean reception
    {
        lsr_val = uart_read_lsr();
 
        if (lsr_val & (UART_LSR_OE | UART_LSR_PE | UART_LSR_FE | UART_LSR_BI))
            rx_err++;   // unexpected error flag set
        else
            rx_ok++;
    }
 
    // Test 7 : All-byte sweep receive 0 - ff
    {
        uint8_t  b;
        uint32_t sweep_err = 0;
 
        for (b = 0x00u; b <= 0xFFu; b++)
        {
            rx_data = uart_rx_byte();
	info_print(rx_data);
 
            if (rx_data != (uint32_t)b)
                sweep_err++;
            else
                rx_ok++;
        }
 
        rx_err += sweep_err;
    }
    send_handshake_to_sv();
 
}
