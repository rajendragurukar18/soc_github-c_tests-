#include "peripheral.h"
 
int main(void)
{   

     uint32_t read_data;
 /*    uint32_t handshake_from_sv_to_c = 0;
   
     
     while (handshake_from_sv_to_c == 0) {
         handshake_from_sv_to_c = wait_for_handshake_from_sv();
     }
*/
     //write
  //   mmio_write(UART_BASE_ADDR + UART_RBR_ADDR,10);
     mmio_write(UART_BASE_ADDR + UART_LCR_ADDR,128);
     mmio_write(UART_BASE_ADDR + UART_DLL_ADDR,27);
     mmio_write(UART_BASE_ADDR + UART_DLH_ADDR,0);
     mmio_write(UART_BASE_ADDR + UART_FCR_ADDR,01);
     mmio_write(UART_BASE_ADDR + UART_LCR_ADDR,03);
     mmio_write(UART_BASE_ADDR + UART_THR_ADDR,20);
     mmio_write(UART_BASE_ADDR + UART_MDR_ADDR,20);



     //READ
     read_data = mmio_read(UART_BASE_ADDR + UART_RBR_ADDR);
	info_print(read_data);
//     read_data = mmio_read(UART_BASE_ADDR + UART_THR_ADDR);
//	info_print(read_data);

     read_data = mmio_read(UART_BASE_ADDR + UART_DLL_ADDR);
	info_print(read_data);

     read_data = mmio_read(UART_BASE_ADDR + UART_DLH_ADDR);
	info_print(read_data);

//    read_data = mmio_read(UART_BASE_ADDR + UART_FCR_ADDR);
//	info_print(read_data);

     read_data = mmio_read(UART_BASE_ADDR + UART_LCR_ADDR);
	info_print(read_data);

     read_data = mmio_read(UART_BASE_ADDR + UART_LSR_ADDR);
	info_print(read_data);

     read_data = mmio_read(UART_BASE_ADDR + UART_MDR_ADDR);
	info_print(read_data);

	//ASSERTING SOFT PRST
    mmio_write(CLK_RST_BASE_ADDR + RST_CTRL_ADDR,UART_RSTN_BIT);
	info_print(PER_RSTN_BIT);
    read_data = mmio_read(CLK_RST_BASE_ADDR + CLK_RST_STATUS_ADDR);
        info_print(read_data);   


     //write
  //   mmio_write(UART_BASE_ADDR + UART_RBR_ADDR,10);
     mmio_write(UART_BASE_ADDR + UART_LCR_ADDR,128);
     mmio_write(UART_BASE_ADDR + UART_DLL_ADDR,27);
     mmio_write(UART_BASE_ADDR + UART_DLH_ADDR,0);
     mmio_write(UART_BASE_ADDR + UART_FCR_ADDR,01);
     mmio_write(UART_BASE_ADDR + UART_LCR_ADDR,03);
     mmio_write(UART_BASE_ADDR + UART_THR_ADDR,20);
     mmio_write(UART_BASE_ADDR + UART_MDR_ADDR,20);



	//DEASSERTING SOFT PRST
    mmio_write(CLK_RST_BASE_ADDR + RST_CTRL_ADDR,(!UART_RSTN_BIT));
	info_print(!PER_RSTN_BIT);
    read_data = mmio_read(CLK_RST_BASE_ADDR + CLK_RST_STATUS_ADDR);
        info_print(read_data);   


     //write
  //   mmio_write(UART_BASE_ADDR + UART_RBR_ADDR,10);
     mmio_write(UART_BASE_ADDR + UART_LCR_ADDR,128);
     mmio_write(UART_BASE_ADDR + UART_DLL_ADDR,27);
     mmio_write(UART_BASE_ADDR + UART_DLH_ADDR,0);
     mmio_write(UART_BASE_ADDR + UART_FCR_ADDR,01);
     mmio_write(UART_BASE_ADDR + UART_LCR_ADDR,03);
     mmio_write(UART_BASE_ADDR + UART_THR_ADDR,20);
     mmio_write(UART_BASE_ADDR + UART_MDR_ADDR,20);



     //READ
     read_data = mmio_read(UART_BASE_ADDR + UART_RBR_ADDR);
	info_print(read_data);
//     read_data = mmio_read(UART_BASE_ADDR + UART_THR_ADDR);
//	info_print(read_data);

     read_data = mmio_read(UART_BASE_ADDR + UART_DLL_ADDR);
	info_print(read_data);

     read_data = mmio_read(UART_BASE_ADDR + UART_DLH_ADDR);
	info_print(read_data);

 //    read_data = mmio_read(UART_BASE_ADDR + UART_FCR_ADDR);
//	info_print(read_data);

     read_data = mmio_read(UART_BASE_ADDR + UART_LCR_ADDR);
	info_print(read_data);

     read_data = mmio_read(UART_BASE_ADDR + UART_LSR_ADDR);
	info_print(read_data);

     read_data = mmio_read(UART_BASE_ADDR + UART_MDR_ADDR);
	info_print(read_data);


	//ASSERTING SOFT PRST
    mmio_write(CLK_RST_BASE_ADDR + RST_CTRL_ADDR,UART_RSTN_BIT);
	info_print(PER_RSTN_BIT);
    read_data = mmio_read(CLK_RST_BASE_ADDR + CLK_RST_STATUS_ADDR);
        info_print(read_data);   



     //READ
     read_data = mmio_read(UART_BASE_ADDR + UART_RBR_ADDR);
	info_print(read_data);
//     read_data = mmio_read(UART_BASE_ADDR + UART_THR_ADDR);
//	info_print(read_data);

     read_data = mmio_read(UART_BASE_ADDR + UART_DLL_ADDR);
	info_print(read_data);

     read_data = mmio_read(UART_BASE_ADDR + UART_DLH_ADDR);
	info_print(read_data);

 //    read_data = mmio_read(UART_BASE_ADDR + UART_FCR_ADDR);
//	info_print(read_data);

     read_data = mmio_read(UART_BASE_ADDR + UART_LCR_ADDR);
	info_print(read_data);

     read_data = mmio_read(UART_BASE_ADDR + UART_LSR_ADDR);
	info_print(read_data);

     read_data = mmio_read(UART_BASE_ADDR + UART_MDR_ADDR);
	info_print(read_data);



	send_handshake_to_sv();

}
