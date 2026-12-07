ENTRY(_post_cqe_hook)
MEMORY {
    DRAM_CODE (rwx) : ORIGIN = 0x21100000, LENGTH = 0xD000
    SRAM_BSS  (rwx) : ORIGIN = 0x1006A000, LENGTH = 0x4000
}
SECTIONS {
    .text 0x21100000 : {
        *(.text.entry)
        *(.text*)
        *(.rodata*)
    } > DRAM_CODE
    .data : {
        *(.data*)
        . = ALIGN(4);
        _text_end = .;
    } > DRAM_CODE
    .bss (NOLOAD) : {
        . = ALIGN(4);
        __bss_start = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        __bss_end = .;
    } > SRAM_BSS
}
