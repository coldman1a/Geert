ENTRY(_start)
SECTIONS
{
    . = 0x100000;   /* Coldcore draait vanaf 1 MiB */
    .text : { *(.text) }
    .rodata : { *(.rodata) }
    .data : { *(.data) }
    .bss : { __bss_start = .; *(.bss) *(COMMON) . = ALIGN(4); __bss_end = .; }
    /DISCARD/ : { *(.eh_frame) *(.comment) *(.note*) }
}
