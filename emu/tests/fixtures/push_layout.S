.text
.global _start
_start:
 la $sp,stack_top
 la $r20,result
 movi $r6,0x66
 movi $r7,0x77
 movi $r8,0x88
 movi $r9,0x99
 movi $fp,0x28
 movi $gp,0x29
 la $lp,after_pop
 push25 $r8,#24
 mov55 $r0,$sp
 lmw.bi $r1,[$r0],$r12,#0
 smw.bi $r1,[$r20],$r12,#0
 movi $r6,0
 movi $r7,0
 movi $r8,0
 movi $fp,0
 movi $gp,0
 pop25 $r8,#24
after_pop:
 la $r0,result
 lmw.bim $r8,[$r0],$r19,#0
.global test_done
test_done: break 0
.section .bss
.align 3
.global result
result: .space 48
.space 8192
stack_top:
