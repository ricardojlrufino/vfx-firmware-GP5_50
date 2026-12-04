.text
.global _start, snapshot, done
_start:
 movi $sp,0x70000
 movi $r6,6
 movi $r7,7
 movi $r8,8
 movi $fp,28
 movi $gp,29
 movi $lp,30
 push25 $r8,24
snapshot:
 j snapshot
