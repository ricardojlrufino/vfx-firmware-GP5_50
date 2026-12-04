.text
.global _start
_start:
 la $gp,area
 la $r20,result
 movi $r0,0x81
 sbi.gp $r0,[+#-16]
 lbi.gp $r1,[+#-16]
 lbsi.gp $r2,[+#-16]
 swi $r1,[$r20]
 swi $r2,[$r20+#4]
 movi $r0,0x8001
 shi.gp $r0,[+#-12]
 lhi.gp $r3,[+#-12]
 lhsi.gp $r4,[+#-12]
 swi $r3,[$r20+#8]
 swi $r4,[$r20+#12]
 sbi.gp $r0,[+#16]
 lbi.gp $r1,[+#16]
 swi $r1,[$r20+#16]
 shi.gp $r0,[+#12]
 lhsi.gp $r4,[+#12]
 swi $r4,[$r20+#20]
 addi.gp $r5,#-16
 swi $r5,[$r20+#24]
 swi.gp $r5,[+#-8]
 lwi.gp $r6,[+#-8]
 swi $r6,[$r20+#28]
 la $r0,result
 lmw.bim $r8,[$r0],$r19,#0
.global test_done
test_done: break 0
.section .bss
.align 3
.space 64
area: .space 64
.global result
result: .space 48
