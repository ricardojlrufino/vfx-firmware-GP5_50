/* Appended after the end of section 0x63 (DSP flash 0xFD38); the library starts at 0x14000. No RAM. */
MEMORY { FLASH (rx) : ORIGIN = 0xFD38, LENGTH = 0x14000 - 0xFD38 }
SECTIONS
{
  .text : { KEEP(*(.text.vfx_dsp_boot)) KEEP(*(.text.vfx_cmd)) *(.text*) *(.rodata*) } > FLASH
  .data : { *(.data*) } > FLASH
  .bss  : { *(.bss*) *(COMMON) } > FLASH
  /DISCARD/ : { *(.ARM.*) *(.comment) }
}
ASSERT(SIZEOF(.data) == 0 && SIZEOF(.bss) == 0, "the DSP patch must not use RAM variables")
