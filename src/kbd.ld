/* win32k reads only the .data section of a layout DLL, so code and tables all go there. */
SECTIONS
{
  . = __section_alignment__;
  . += __image_base__;
  .data BLOCK(__section_alignment__) : { *(.text .text.*) *(.data .data.*) *(.rdata .rdata.*) *(.bss COMMON) }
  .edata BLOCK(__section_alignment__) : { *(.edata) }
  .rsrc BLOCK(__section_alignment__) : { *(.rsrc) *(SORT(.rsrc$*)) }
  .reloc BLOCK(__section_alignment__) : { *(.reloc) }
  /DISCARD/ : { *(.pdata .pdata.*) *(.xdata .xdata.*) *(.idata*) *(.eh_frame*) *(.comment) *(.note*) *(.debug*) }
}
