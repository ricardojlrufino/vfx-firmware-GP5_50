.text
.global _start,snapshot
_start:
 movi $r0,0x12345
 sethi $r1,0x3ff80
 fmtdr $r0,$fd0
 movi $r2,0
 sethi $r3,0xc0000
 fmtdr $r2,$fd1
 fcpysd $fd2,$fd0,$fd1
 fmfdr $r4,$fd2
 fmfsr $r6,$fs0
 fmfsr $r7,$fs1
snapshot:
 j snapshot
