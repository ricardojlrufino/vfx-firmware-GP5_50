.text
.global _start
_start:
 movi $r0,0
 sethi $r1,0x3ff80
 fmtdr $r0,$fd0
 movi $r2,0
 sethi $r3,0xc0020
 fmtdr $r2,$fd1
 la $r20,result
 faddd $fd2,$fd0,$fd1
 fmfdr $r4,$fd2
 swi $r4,[$r20]
 swi $r5,[$r20+#4]
 fsubd $fd2,$fd0,$fd1
 fmfdr $r4,$fd2
 swi $r4,[$r20+#8]
 swi $r5,[$r20+#12]
 fmuld $fd2,$fd0,$fd1
 fmfdr $r4,$fd2
 swi $r4,[$r20+#16]
 swi $r5,[$r20+#20]
 fdivd $fd2,$fd1,$fd0
 fmfdr $r4,$fd2
 swi $r4,[$r20+#24]
 swi $r5,[$r20+#28]
 fcpysd $fd2,$fd0,$fd1
 fmfdr $r4,$fd2
 swi $r4,[$r20+#32]
 swi $r5,[$r20+#36]
 fmfsr $r6,$fs0
 fmfsr $r7,$fs1
 swi $r6,[$r20+#40]
 swi $r7,[$r20+#44]
 la $r0,result
 lmw.bim $r8,[$r0],$r19,#0
.global test_done
test_done: break 0
.section .bss
.align 3
.global result
result: .space 48
