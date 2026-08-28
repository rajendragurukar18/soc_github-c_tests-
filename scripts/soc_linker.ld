ENTRY(_start)

MEMORY {
  IMEM (rx)  : ORIGIN = 0x00000000, LENGTH = 64K
  DMEM (rwx) : ORIGIN = 0x00010000, LENGTH = 64K
}

SECTIONS {
  . = ORIGIN(IMEM);

    .text : {
        *(.text.start)
        *(.text)
    } > IMEM

  .text.page1 0x00001000 : { KEEP(*(.text.page1 )) } > IMEM
  .text.page2 0x00002000 : { KEEP(*(.text.page2 )) } > IMEM
  .text.page3 0x00003000 : { KEEP(*(.text.page3 )) } > IMEM
  .text.page4 0x00004000 : { KEEP(*(.text.page4 )) } > IMEM
  .text.page5 0x00005000 : { KEEP(*(.text.page5 )) } > IMEM
  .text.page6 0x00006000 : { KEEP(*(.text.page6 )) } > IMEM
  .text.page7 0x00007000 : { KEEP(*(.text.page7 )) } > IMEM
  .text.page8 0x00008000 : { KEEP(*(.text.page8 )) } > IMEM
  .text.page9 0x00009000 : { KEEP(*(.text.page9 )) } > IMEM
  .text.page10 0x0000A000: { KEEP(*(.text.page10)) } > IMEM
  .text.page11 0x0000B000: { KEEP(*(.text.page11)) } > IMEM
/*  .text.page12 0x0000C000: { KEEP(*(.text.page12)) } > IMEM */ 
/*  .text.page13 0x0000D000: { KEEP(*(.text.page13)) } > IMEM */
/*  .text.page14 0x0000E000: { KEEP(*(.text.page14)) } > IMEM */
/*  .text.page15 0x0000F000: { KEEP(*(.text.page15)) } > IMEM */

  . = ORIGIN(DMEM);

    .rodata : { *(.rodata*) } > DMEM
    .data   : { *(.data*)   } > DMEM
    .bss    : { *(.bss*) *(COMMON) } > DMEM

  . = ALIGN(4);
  /*_stack_top = ORIGIN(RAM) + LENGTH(RAM);*/
  _stack_top = 0x0001ffec;

  /*Exception handler memory details*/

  .irq0_handler 0x0000C000 :
    {
    KEEP(*(.irq0_handler))
    } > IMEM
   
  .irq1_handler 0x0000C400 :
    {
    KEEP(*(.irq1_handler))
    } > IMEM

  .irq2_handler 0x0000C800 :
    {
    KEEP(*(.irq2_handler))
    } > IMEM

  .irq3_handler 0x0000CC00 :
    {
    KEEP(*(.irq3_handler))
    } > IMEM

  .irq4_handler 0x0000D000 :
    {
    KEEP(*(.irq4_handler))
    } > IMEM
 
  .irq5_handler 0x0000D400 :
    {
    KEEP(*(.irq5_handler))
    } > IMEM

   .irq6_handler 0x0000D800 :
    {
    KEEP(*(.irq6_handler))
    } > IMEM

  .irq7_handler 0x0000DC00 :
    {
    KEEP(*(.irq7_handler))
    } > IMEM

  .irq8_handler 0x0000E000 :
    {
    KEEP(*(.irq8_handler))
    } > IMEM

  .irq9_handler 0x0000E400 :
    {
        KEEP(*(.irq9_handler))
    } > IMEM
    
  .irq10_handler 0x0000E800 :
   {
       KEEP(*(.irq10_handler))
   } > IMEM
   
  .irq11_handler 0x0000EC00 :
   {
       KEEP(*(.irq11_handler))
   } > IMEM
   
  .irq12_handler 0x0000F000 :
   {
       KEEP(*(.irq12_handler))
   } > IMEM
   
  .irq13_handler 0x0000F400 :
   {
       KEEP(*(.irq13_handler))
   } > IMEM
   
  .irq14_handler 0x0000F800 :
   {
       KEEP(*(.irq14_handler))
   } > IMEM
   
  .irq15_handler 0x0000FC00 :
   {
       KEEP(*(.irq15_handler))
   } > IMEM

}
