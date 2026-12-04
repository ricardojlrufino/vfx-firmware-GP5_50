.text
.global _start,snapshot
_start:
 movi $r1,123
 movi $r2,10
 divr $r0,$r0,$r1,$r2
 divr $r3,$r4,$r1,$r2
snapshot:
 j snapshot
