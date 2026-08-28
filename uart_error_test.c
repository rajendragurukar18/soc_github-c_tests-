#include "peripheral.h"
int main(void)
{
    uint32_t handshake_from_sv_to_c = 0;
    uint32_t lsr_data;
    uint32_t rx_data;
    	mmio_write(UART_BASE_ADDR + UART_INVALID_ADDR, UART_LCR_DLAB);    	


       /* -- 1. Parity error -- */
    uart_init(UART_BAUD_DIV_27,
              UART_LCR_8BIT | UART_LCR_PARITY_EN | UART_LCR_EVEN_PAR,
              UART_FCR_FIFO_EN, UART_MDR_OSM_16X);
	send_handshake_to_sv();

	while(handshake_from_sv_to_c == 0)
	{
    	handshake_from_sv_to_c = wait_for_handshake_from_sv();
	}

	handshake_from_sv_to_c = 0;
    /* SV injects wrong-parity byte on RXD after seeing even-parity LCR write */
    uart_wait_dr();

    /* PE=1 expected */
    CHECK(1u, (uart_read_lsr() & UART_LSR_PE) ? 1u : 0u);
	lsr_data= uart_read_lsr();
	info_print(lsr_data);	

    /* Clear sequence: LSR read then RBR read */
    (void)mmio_read(UART_BASE_ADDR + UART_LSR_ADDR);
    (void)mmio_read(UART_BASE_ADDR + UART_RBR_ADDR);

    /* PE=0 after clear */
    CHECK(0u, (uart_read_lsr() & UART_LSR_PE) ? 1u : 0u);
   
    /* SV injects wrong-parity byte on RXD after seeing even-parity LCR write */
    uart_wait_dr();

    /* PE=1 expected */
    CHECK(1u, (uart_read_lsr() & UART_LSR_PE) ? 1u : 0u);
	lsr_data= uart_read_lsr();
	info_print(lsr_data);	

    /* Clear sequence: LSR read then RBR read */
    (void)mmio_read(UART_BASE_ADDR + UART_LSR_ADDR);
    (void)mmio_read(UART_BASE_ADDR + UART_RBR_ADDR);

    /* PE=0 after clear */
    CHECK(0u, (uart_read_lsr() & UART_LSR_PE) ? 1u : 0u);

    /* -- 2. Framing error -- */
    uart_init(UART_BAUD_DIV_27, UART_LCR_8BIT,
              UART_FCR_FIFO_EN, UART_MDR_OSM_16X);
	send_handshake_to_sv();

	while(handshake_from_sv_to_c == 0)
	{
    	handshake_from_sv_to_c = wait_for_handshake_from_sv();
	}

	handshake_from_sv_to_c = 0;
    /* SV drives bad stop bit on RXD */
    uart_wait_dr();

    /* FE=1 expected */
    CHECK(1u, (uart_read_lsr() & UART_LSR_FE) ? 1u : 0u);
	lsr_data= uart_read_lsr();
	info_print(lsr_data);	
    (void)mmio_read(UART_BASE_ADDR + UART_LSR_ADDR);
    (void)mmio_read(UART_BASE_ADDR + UART_RBR_ADDR);

    /* FE=0 after clear */
    CHECK(0u, (uart_read_lsr() & UART_LSR_FE) ? 1u : 0u);
lsr_data= uart_read_lsr();
	info_print(lsr_data);

 	/* SV drives bad stop bit on RXD */
    uart_wait_dr();

    /* FE=1 expected */
    CHECK(1u, (uart_read_lsr() & UART_LSR_FE) ? 1u : 0u);
	lsr_data= uart_read_lsr();
	info_print(lsr_data);	
    (void)mmio_read(UART_BASE_ADDR + UART_LSR_ADDR);
    (void)mmio_read(UART_BASE_ADDR + UART_RBR_ADDR);

    /* FE=0 after clear */
    CHECK(0u, (uart_read_lsr() & UART_LSR_FE) ? 1u : 0u);
lsr_data= uart_read_lsr();
	info_print(lsr_data);	
    /* -- 3. Overrun error -- */
    uart_init_default();
send_handshake_to_sv();

	while(handshake_from_sv_to_c == 0)
	{
    	handshake_from_sv_to_c = wait_for_handshake_from_sv();
	}

	handshake_from_sv_to_c = 0;
    /* SV floods RXD with 20 bytes faster than C reads RBR */
    /* C deliberately does NOT read RBR between arrivals   */
    uart_wait_temt();

    /* OE=1 expected */
    CHECK(1u, (uart_read_lsr() & UART_LSR_OE) ? 1u : 0u);
	lsr_data= uart_read_lsr();
	info_print(lsr_data);	
    (void)mmio_read(UART_BASE_ADDR + UART_LSR_ADDR);
    (void)mmio_read(UART_BASE_ADDR + UART_RBR_ADDR);

    /* OE=0 after clear */
    CHECK(0u, (uart_read_lsr() & UART_LSR_OE) ? 1u : 0u);
	lsr_data= uart_read_lsr();
	info_print(lsr_data);	
    /* -- 4. Break -- */
    uart_init(UART_BAUD_DIV_27, UART_LCR_8BIT,
              UART_FCR_FIFO_EN, UART_MDR_OSM_16X);
	send_handshake_to_sv();

	while(handshake_from_sv_to_c == 0)
	{
    	handshake_from_sv_to_c = wait_for_handshake_from_sv();
	}

	handshake_from_sv_to_c = 0;
    /* SV holds RXD LOW for > 1 full frame */
    uart_wait_dr();

    /* BI=1 expected */
    CHECK(1u, (uart_read_lsr() & UART_LSR_BI) ? 1u : 0u);
	lsr_data= uart_read_lsr();
	info_print(lsr_data);	
    (void)mmio_read(UART_BASE_ADDR + UART_LSR_ADDR);
    (void)mmio_read(UART_BASE_ADDR + UART_RBR_ADDR);

    /* BI=0 after clear */
    CHECK(0u, (uart_read_lsr() & UART_LSR_BI) ? 1u : 0u);
	lsr_data= uart_read_lsr();
	info_print(lsr_data);	
   
    send_handshake_to_sv();

}
