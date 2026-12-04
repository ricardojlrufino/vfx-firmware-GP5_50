.text
.global _start
_start:
 movi $r0,123
 movi $r1,-7
 add $r2,$r0,$r1
.global done
done:
 break 0
