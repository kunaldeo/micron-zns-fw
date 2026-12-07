ENTRY(hs3_fast_read_entry)
MEMORY {
    DRAM_HS3 (rwx) : ORIGIN = 0x2110D000, LENGTH = 0x0F00
}
SECTIONS {
    .text 0x2110D000 : {
        *(.text.entry)
        *(.text*)
        *(.rodata*)
    } > DRAM_HS3
    .data : {
        *(.data*)
        . = ALIGN(4);
        _hs3_text_end = .;
    } > DRAM_HS3
    .bss : {
        . = ALIGN(4);
        __hs3_bss_start = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        __hs3_bss_end = .;
    } > DRAM_HS3
}
