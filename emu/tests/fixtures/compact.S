.text
.global _start
_start:
 la $r20,result
 movi $r0,0x1234
 movi $r1,0xabcd
 movi $r2,-1
 movi $r3,0x80
 movi $r4,0x100
 movi $r5,0x5555
 movi $r6,0x7fff
 movi $r7,0x4000
 fexti33 $r0,#0
 fexti33 $r1,#1
 fexti33 $r2,#2
 fexti33 $r3,#3
 fexti33 $r4,#4
 fexti33 $r5,#5
 fexti33 $r6,#6
 fexti33 $r7,#7
 smw.bi $r0,[$r20],$r7,#0
 movi $r16,#1
 movi $r17,#2
 movi $r18,#3
 movi $r19,#4
 add45 $r16,$r17
 add45 $r18,$r19
 swi $r16,[$r20+#32]
 swi $r17,[$r20+#36]
 swi $r18,[$r20+#40]
 swi $r19,[$r20+#44]
 la $r0,result
 lmw.bim $r8,[$r0],$r19,#0
.global test_done
test_done: break 0
.section .bss
.align 3
.global result
result: .space 48
