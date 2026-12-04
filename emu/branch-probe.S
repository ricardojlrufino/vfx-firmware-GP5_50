.text
.global _start,snapshot
_start:
 movi $r0,-1
 movi $r1,0
 beqc $r0,-1,matched
 movi $r1,1
matched:
 movi $r2,0
 bnec $r0,-1,not_equal
 movi $r2,2
not_equal:
snapshot:
 j snapshot
