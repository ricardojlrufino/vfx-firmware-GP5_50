.text
.global _start
_start:
 movi $r0,0x12345
 sethi $r1,0xbff80
 fmtdr $r0,$fd0
 fcpysd $fd1,$fd0,$fd0
 fmfdr $r2,$fd1
 la $r20,result
 swi $r0,[$r20]
 swi $r1,[$r20+#4]
 swi $r2,[$r20+#8]
 swi $r3,[$r20+#12]
 la $r0,result
 lmw.bim $r8,[$r0],$r19,#0
.global test_done
test_done: break 0
.section .bss
.align 3
.global result
result: .space 48
