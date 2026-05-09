/*
 * ===========================================================================
 * STM32F103C8Tx 链接脚本
 * ===========================================================================
 * 目标芯片: STM32F103C8T6 (中容量器件)
 *   Flash:  64KB  @ 0x08000000
 *   SRAM:   20KB  @ 0x20000000
 *
 * 本文件由 ST 官方链接脚本模板简化而来，适用于 arm-none-eabi-gcc 工具链。
 * ===========================================================================
 */

/* 入口点 */
ENTRY(Reset_Handler)

/* 初始栈指针 = SRAM 末尾 */
_estack = ORIGIN(RAM) + LENGTH(RAM);

/* 堆栈大小定义 (可在编译时通过 --defsym 覆盖) */
_Min_Heap_Size  = 0x200;  /* 512 字节堆空间 */
_Min_Stack_Size = 0x400;  /* 1024 字节栈空间 */

/*
 * ===========================================================================
 * 存储器布局
 * ===========================================================================
 */
MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 64K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 20K
}

/*
 * ===========================================================================
 * 段 (Section) 定义
 * ===========================================================================
 */
SECTIONS
{
    /* ---- 中断向量表 (必须位于 Flash 起始地址) ---- */
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } >FLASH

    /* ---- 代码段 ---- */
    .text :
    {
        . = ALIGN(4);
        *(.text)
        *(.text*)
        *(.glue_7)
        *(.glue_7t)

        KEEP(*(.init))
        KEEP(*(.fini))

        . = ALIGN(4);
        _etext = .;
    } >FLASH

    /* ---- 只读数据段 ---- */
    .rodata :
    {
        . = ALIGN(4);
        *(.rodata)
        *(.rodata*)
        . = ALIGN(4);
    } >FLASH

    /* ---- ARM 异常展开表 ---- */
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

    /* ---- 预初始化数组 ---- */
    .preinit_array :
    {
        PROVIDE_HIDDEN(__preinit_array_start = .);
        KEEP(*(.preinit_array*))
        PROVIDE_HIDDEN(__preinit_array_end = .);
    } >FLASH

    .init_array :
    {
        PROVIDE_HIDDEN(__init_array_start = .);
        KEEP(*(SORT(.init_array.*)))
        KEEP(*(.init_array*))
        PROVIDE_HIDDEN(__init_array_end = .);
    } >FLASH

    .fini_array :
    {
        PROVIDE_HIDDEN(__fini_array_start = .);
        KEEP(*(SORT(.fini_array.*)))
        KEEP(*(.fini_array*))
        PROVIDE_HIDDEN(__fini_array_end = .);
    } >FLASH

    /* ---- 初始化数据段 (从 Flash 加载到 RAM) ---- */
    _sidata = LOADADDR(.data);

    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data)
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } >RAM AT> FLASH

    /* ---- 未初始化数据段 (BSS) ---- */
    .bss :
    {
        . = ALIGN(4);
        _sbss = .;
        __bss_start__ = _sbss;
        *(.bss)
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
        __bss_end__ = _ebss;
    } >RAM

    /* ---- 堆空间 ---- */
    ._user_heap_stack :
    {
        . = ALIGN(8);
        PROVIDE(end = .);
        PROVIDE(_end = .);
        . = . + _Min_Heap_Size;
        . = . + _Min_Stack_Size;
        . = ALIGN(8);
    } >RAM

    /* ---- 丢弃调试信息中的多余段 ---- */
    /DISCARD/ :
    {
        libc.a(*)
        libm.a(*)
        libgcc.a(*)
    }

    .ARM.attributes 0 : { *(.ARM.attributes) }
}