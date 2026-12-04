.text
.global _start
_start:
  movi $r0,0x1234
  movi $r1,-1
  fexti33 $r1,1
  movi $r2,-1
  bmski33 $r2,4
  movi $r3,0x12345
  x11b33 $r3,$r3
  movi $r4,0x12345
  xlsb33 $r4,$r4
  j .
