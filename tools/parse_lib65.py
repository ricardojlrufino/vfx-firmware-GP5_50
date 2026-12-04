"""Parse the GP-50 effect library (section 0x65 + 0x10000 = flash 0x1A0000) using the app's own structure.
Usage: python3 -I parse_lib65.py sec_65.bin"""
import struct, sys
d = open(sys.argv[1], 'rb').read()
w = lambda o: struct.unpack_from('<I', d, o)[0]
B = 0x10000
NAMES = ['NR','PRE','DST','AMP','CAB','EQ','MOD','DLY','RVB','blk9']
total = 0
for blk in range(10):
    ent = w(B + 0x14 + 4 * blk); cnt = w(B + ent)
    print('block %d %s: %d effects' % (blk, NAMES[blk], cnt))
    for i in range(cnt):
        rec = B + w(B + ent + 4 + 4 * i); n = d[rec + 8]
        pool = rec + 0x10 + 0x18 * n
        strs = []
        p = pool
        for _ in range(n + 2):
            e = d.find(b'\0', p); strs.append(d[p:e].decode('latin1')); p = e + 1
        cat = struct.unpack_from('<H', d, rec + 14)[0]
        print('  [%2d] id=%#010x flag=%#04x n=%d name=%r cat=%r params=%r' % (
            i, w(rec), d[rec + 9], n, strs[0], strs[1] if cat else None, strs[2 if cat else 1:][:n]))
        total += 1
print('total', total)
