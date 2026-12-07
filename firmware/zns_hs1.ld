MEMORY {
    DRAM_HS1 (rwx) : ORIGIN = 0x21111500, LENGTH = 0x600
}
ENTRY(zns_hs1_entry)
SECTIONS {
    .text 0x21111500 : {
        *(.text.entry)
        *(.text .text.*)
        *(.rodata .rodata.*)
    } > DRAM_HS1
    /DISCARD/ : { *(.comment) *(.note.*) *(.eh_frame*) }
}
