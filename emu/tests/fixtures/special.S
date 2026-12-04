.text
.global _start
_start:
 la $sp,stack_top
 la $gp,result
 movi $r6,123
 smw.adm $r6,[$sp],$r6,#0x2
 movi $r6,0
 lmw.bim $r6,[$sp],$r6,#0x2
 swi.gp $r6,[+#0]
 la $lp,after_pop
 movi $r6,456
 push25 $r6,#0
 movi $r6,0
 pop25 $r6,#0
after_pop:
 swi.gp $r6,[+#4]
 addi.gp $r1,#8
 movi $r2,-99
 swi $r2,[$r1]
 lwi.gp $r3,[+#8]
 la $r0,result
 lmw.bim $r8,[$r0],$r19,#0
.global test_done
test_done:
 break 0
.section .bss
.align 3
.global result
result: .space 48
.space 8192
stack_top:
