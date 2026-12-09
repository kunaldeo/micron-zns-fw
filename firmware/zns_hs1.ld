MEMORY {
    DRAM_HS1 (rwx) : ORIGIN = 0x21111100, LENGTH = 0xA00
}
ENTRY(zns_hs1_entry)
SECTIONS {
    .text 0x21111100 : {
        *(.text.entry)
        *(.text .text.*)
        *(.rodata .rodata.*)
    } > DRAM_HS1
    /DISCARD/ : { *(.comment) *(.note.*) *(.eh_frame*) }
}
