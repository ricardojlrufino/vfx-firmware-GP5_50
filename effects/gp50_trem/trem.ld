/* MOD window: code at 0x1000A000, capacity 0x2000 (map 5.2). State (.bss) follows the code in the same window. */
MEMORY { WIN (rwx) : ORIGIN = 0x1000A000, LENGTH = 0x2000 }
SECTIONS {
  .text : { KEEP(*(.text.init)) *(.text.init) *(.text .text.*) *(.rodata .rodata.*) . = ALIGN(4); } > WIN
  .bss (NOLOAD) : { *(.bss .bss.*) *(COMMON) . = ALIGN(4); } > WIN
  /DISCARD/ : { *(.data .data.*) *(.ARM.*) *(.comment) *(.note*) }
}
ENTRY(init)
