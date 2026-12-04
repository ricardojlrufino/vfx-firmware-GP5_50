.text
.global _start
_start:
 la $sp,stack_top
 la $gp,_SDA_BASE_
 jal main
 la $r0,result
 lmw.bim $r8,[$r0],$r19,#0
.global test_done
test_done:
 break 0
.section .bss
.align 3
.space 8192
stack_top:
