ENTRY(hs2_fast_write_entry)
MEMORY {
    DRAM_HS2 (rwx) : ORIGIN = 0x2110E000, LENGTH = 0x3000
}
SECTIONS {
    .text 0x2110E000 : {
        *(.text.entry)
        *(.text*)
        *(.rodata*)
    } > DRAM_HS2
    .data : {
        *(.data*)
        . = ALIGN(4);
        _hs2_text_end = .;
    } > DRAM_HS2
    .bss : {
        . = ALIGN(4);
        __hs2_bss_start = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        __hs2_bss_end = .;
    } > DRAM_HS2
}
