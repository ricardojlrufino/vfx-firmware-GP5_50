"""Parse the GP-50 DSP effect-module library (section 0x67, DSP flash 0x14000).
Usage: python3 -I parse_dsplib67.py sec_67.bin [sec_65.bin]"""
import struct, sys
d = open(sys.argv[1], 'rb').read()
w = lambda o: struct.unpack_from('<I', d, o)[0]
names = {}
if len(sys.argv) > 2:  # names from the app library for the same (block,index)
    a = open(sys.argv[2], 'rb').read(); B = 0x10000
    wa = lambda o: struct.unpack_from('<I', a, o)[0]
    for blk in range(10):
        ent = wa(B + 0x14 + 4 * blk)
        for i in range(wa(B + ent)):
            rec = B + wa(B + ent + 4 + 4 * i); n = a[rec + 8]; p = rec + 0x10 + 0x18 * n
            names[(blk, i)] = (wa(rec), a[p:a.find(b'\0', p)].decode('latin1'))
print('hdr: %s' % [hex(w(4 * i)) for i in range(5)])
mods = []
for blk in range(10):
    ent = w(0x14 + 4 * blk)
    for i in range(w(ent)):
        mods.append((blk, i, w(ent + 4 + 4 * i)))
mods.sort(key=lambda m: m[2])
for k, (blk, i, off) in enumerate(mods):
    end = mods[k + 1][2] if k + 1 < len(mods) else len(d)
    h = [w(off + 4 * j) for j in range(8)]
    nm = names.get((blk, i), ('?', '?'))
    print('blk%d[%2d] %-14s off=%#08x size=%#06x hdr=%s' % (blk, i, nm[1], off, end - off, ' '.join('%08x' % x for x in h)))
