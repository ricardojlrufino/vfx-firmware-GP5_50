.text
.global _start
_start:
 la $r20,result
 movi $r0,-1
 movi $r1,0
 beqc $r0,-1,matched
 movi $r1,1
matched:
 movi $r2,0
 bnec $r0,-1,not_equal
 movi $r2,2
not_equal:
 swi $r1,[$r20]
 swi $r2,[$r20+#4]
 movi $r3,-1
 bmski33 $r3,#4
 swi $r3,[$r20+#8]
 movi $r3,0x12345
 x11b33 $r4,$r3
 xlsb33 $r5,$r3
 swi $r4,[$r20+#12]
 swi $r5,[$r20+#16]
 la $r0,result
 lmw.bim $r8,[$r0],$r19,#0
.global test_done
test_done: break 0
.section .bss
.align 3
.global result
result: .space 48
