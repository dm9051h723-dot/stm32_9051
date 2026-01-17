/*
******************************************************************************
**
**  File        : STM32H723ZGT_CUSTOM.ld
**
**  Abstract    : Custom Linker script for STM32H723ZGT
**
**  客戶記憶體配置需求:
**    - DTCMRAM (128K) - 放置 DSP 資料 (big_data_section ~104KB)
**    - RAM_D1 (320K)  - 放置 Web 資料 (RTOS Heap, LWIP Heap, 一般變數)
**    - FLASH (896K)   - 程式碼 (1024K - 128K 設定儲存區)
**
**  Flash 配置:
**    Sector 0-6: 0x08000000 - 0x080DFFFF (896KB) - 程式碼
**    Sector 7:   0x080E0000 - 0x080FFFFF (128KB) - 設定儲存區
**
**  Target      : STMicroelectronics STM32H723ZGT6
**
*****************************************************************************
*/

/* Entry Point */
ENTRY(Reset_Handler)

/* Highest address of the user mode stack - 放在 RAM_D1 頂端 */
_estack = ORIGIN(RAM_D1) + LENGTH(RAM_D1);    /* end of RAM_D1 */

/* Generate a link error if heap and stack don't fit into RAM */
_Min_Heap_Size = 0x200;       /* required amount of heap (512 bytes) */
_Min_Stack_Size = 0x400;      /* required amount of stack (1024 bytes) */

/* Specify the memory areas */
MEMORY
{
  ITCMRAM (xrw)    : ORIGIN = 0x00000000,   LENGTH = 64K
  DTCMRAM (xrw)    : ORIGIN = 0x20000000,   LENGTH = 128K   /* 放置 DSP 資料 */
  FLASH    (rx)    : ORIGIN = 0x08000000,   LENGTH = 896K   /* 1024K - 128K (Sector 7 保留) */
  RAM_D1  (xrw)    : ORIGIN = 0x24000000,   LENGTH = 320K   /* 放置 Web 資料 */
  RAM_D2  (xrw)    : ORIGIN = 0x30000000,   LENGTH = 32K
  RAM_D3  (xrw)    : ORIGIN = 0x38000000,   LENGTH = 16K
}

/* Define output sections */
SECTIONS
{
  /* The startup code goes first into FLASH */
  .isr_vector :
  {
    . = ALIGN(4);
    KEEP(*(.isr_vector)) /* Startup code */
    . = ALIGN(4);
  } >FLASH

  /* The program code and other data goes into FLASH */
  .text :
  {
    . = ALIGN(4);
    *(.text)           /* .text sections (code) */
    *(.text*)          /* .text* sections (code) */
    *(.glue_7)         /* glue arm to thumb code */
    *(.glue_7t)        /* glue thumb to arm code */
    *(.eh_frame)

    KEEP (*(.init))
    KEEP (*(.fini))

    . = ALIGN(4);
    _etext = .;        /* define a global symbols at end of code */
  } >FLASH

  /* Constant data goes into FLASH */
  .rodata :
  {
    . = ALIGN(4);
    *(.rodata)         /* .rodata sections (constants, strings, etc.) */
    *(.rodata*)        /* .rodata* sections (constants, strings, etc.) */
    . = ALIGN(4);
  } >FLASH

  .ARM.extab :
  {
    *(.ARM.extab* .gnu.linkonce.armextab.*)
  } >FLASH
  .ARM :
  {
    __exidx_start = .;
    *(.ARM.exidx*)
    __exidx_end = .;
  } >FLASH

  .preinit_array :
  {
    PROVIDE_HIDDEN (__preinit_array_start = .);
    KEEP (*(.preinit_array*))
    PROVIDE_HIDDEN (__preinit_array_end = .);
  } >FLASH

  .init_array :
  {
    PROVIDE_HIDDEN (__init_array_start = .);
    KEEP (*(SORT(.init_array.*)))
    KEEP (*(.init_array*))
    PROVIDE_HIDDEN (__init_array_end = .);
  } >FLASH

  .fini_array :
  {
    PROVIDE_HIDDEN (__fini_array_start = .);
    KEEP (*(SORT(.fini_array.*)))
    KEEP (*(.fini_array*))
    PROVIDE_HIDDEN (__fini_array_end = .);
  } >FLASH

  /* used by the startup to initialize data */
  _sidata = LOADADDR(.data);

  /* Initialized data sections goes into RAM_D1, load LMA copy after code */
  .data :
  {
    . = ALIGN(4);
    _sdata = .;        /* create a global symbol at data start */
    *(.data)           /* .data sections */
    *(.data*)          /* .data* sections */
    *(.RamFunc)        /* .RamFunc sections */
    *(.RamFunc*)       /* .RamFunc* sections */

    . = ALIGN(4);
    _edata = .;        /* define a global symbol at data end */
  } >RAM_D1 AT> FLASH

  /* Uninitialized data section - 放在 RAM_D1 (Web 資料區) */
  . = ALIGN(4);
  .bss :
  {
    /* This is used by the startup in order to initialize the .bss section */
    _sbss = .;         /* define a global symbol at bss start */
    __bss_start__ = _sbss;
    *(.bss)
    *(.bss*)
    *(COMMON)

    . = ALIGN(4);
    _ebss = .;         /* define a global symbol at bss end */
    __bss_end__ = _ebss;
  } >RAM_D1

  /*
   * DSP 資料區 - big_data_section 放在 DTCMRAM
   * 包含 ADAU1467 DSP 初始化資料 (~104KB):
   *   - DM1_DATA_Data_IC_1 (~70KB)
   *   - Program_Data_IC_1 (~30KB)
   *   - Param_Data_IC_1 (~6KB)
   *
   * VMA (執行時位址): DTCMRAM
   * LMA (載入位址): FLASH
   * 啟動時需從 Flash 複製到 DTCMRAM
   */
  _siDspData = LOADADDR(.big_data_section);

  .big_data_section :
  {
    . = ALIGN(4);
    _sDspData = .;
    KEEP(*(.big_data_section))
    . = ALIGN(4);
    _eDspData = .;
  } >DTCMRAM AT> FLASH

  /* User_heap_stack section, used to check that there is enough RAM left */
  ._user_heap_stack :
  {
    . = ALIGN(8);
    PROVIDE ( end = . );
    PROVIDE ( _end = . );
    . = . + _Min_Heap_Size;
    . = . + _Min_Stack_Size;
    . = ALIGN(8);
  } >RAM_D1

  /* Remove information from the standard libraries */
  /DISCARD/ :
  {
    libc.a ( * )
    libm.a ( * )
    libgcc.a ( * )
  }

  .ARM.attributes 0 : { *(.ARM.attributes) }
}
