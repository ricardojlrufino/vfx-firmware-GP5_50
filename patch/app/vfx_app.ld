/* Appended after the end of section 0x62 (CPU 0x16C6C0 = 0x10000 + file size); up to the record at 0x176000. */
MEMORY { FLASH (rx) : ORIGIN = 0x16C6C0, LENGTH = 0x176000 - 0x16C6C0 }
SECTIONS
{
  .text : { KEEP(*(.text.vfx_boot)) *(.text*) *(.rodata*) } > FLASH
  .data : { *(.data*) *(.sdata*) } > FLASH
  .bss  : { *(.bss*) *(.sbss*) *(COMMON) } > FLASH
  /DISCARD/ : { *(.comment) *(.note*) }
}
ASSERT(SIZEOF(.data) == 0 && SIZEOF(.bss) == 0, "the app patch must not use RAM variables")
