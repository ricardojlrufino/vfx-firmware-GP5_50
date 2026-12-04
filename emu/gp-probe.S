.text
.global _start,snapshot
_start:
 la $gp,area_end
 movi $r0,0x81
 sbi.gp $r0,[+#-16]
 lbi.gp $r1,[+#-16]
 lbsi.gp $r2,[+#-16]
 movi $r0,0x8001
 shi.gp $r0,[+#-12]
 lhi.gp $r3,[+#-12]
 lhsi.gp $r4,[+#-12]
snapshot:
 j snapshot
.section .bss
.align 3
.space 64
area_end:
