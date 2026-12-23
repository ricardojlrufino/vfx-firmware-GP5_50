#!/usr/bin/env python3
"""Build a GP-50 HTFW image from the original V1.1.0 image with some sections replaced. Writes files only.

Usage:
  python3 -I build_htfw_gp50.py ORIGINAL.bin OUT.bin [--sec 0x62=file] [--sec 0x63=file]
                                [--only 0x63,0x62] [--compress lzo|none]
  python3 -I build_htfw_gp50.py ORIGINAL.bin --selftest

Format (vfx-gp50.md 3.1, OpenGP5 tools/htfw.py): 0x38-byte header, 16-byte section entries, then the payload.
GP-50 V1.1.0 has compression flag 1: the payload is u32 uncompressed size + one LZO1X stream; section offsets,
lengths and CRC-16/MODBUS (stored byte-swapped) refer to the uncompressed data. LZO1X-1 (liblzo2
lzo1x_1_compress) reproduces Valeton's stream byte for byte (--selftest proves it on the original).
The header CRC (0x04, same CRC and byte order) covers the file from 0x06 to the end; Valeton Suite refuses an image
where it is wrong ("not compatible").
Header fields not understood (0x06, 0x20, 0x23, version 0x1C) are kept from the original.
Every output is checked: parsed again, decompressed by liblzo2 and by tools/lzo1x_decode.py, CRCs, and each
section compared with its source.
"""
import argparse, ctypes, hashlib, struct, sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import lzo1x_decode

ORIG_SHA256 = '0e14f2b0'
HDR, ENT = 0x38, 0x10
try:
    _lzo = ctypes.CDLL('liblzo2.so.2')
except OSError:              # reading still works with the Python decoder alone; building needs liblzo2
    _lzo = None


def crc16_modbus(d):
    c = 0xFFFF
    for x in d:
        c ^= x
        for _ in range(8):
            c = (c >> 1) ^ 0xA001 if c & 1 else c >> 1
    return c


def stored_crc(d):
    c = crc16_modbus(d)
    return ((c & 0xFF) << 8) | (c >> 8)


def lzo_compress(data):
    if _lzo is None:
        raise RuntimeError('liblzo2 not found: needed to build an image')
    out = ctypes.create_string_buffer(len(data) + len(data) // 16 + 64 + 3)
    olen = ctypes.c_size_t(0)
    wrk = ctypes.create_string_buffer(65536)
    if _lzo.lzo1x_1_compress(data, ctypes.c_size_t(len(data)), out, ctypes.byref(olen), wrk) != 0:
        raise RuntimeError('lzo1x_1_compress failed')
    return out.raw[:olen.value]


def lzo_decompress(stream, size):
    out = ctypes.create_string_buffer(size)
    olen = ctypes.c_size_t(size)
    r = _lzo.lzo1x_decompress_safe(stream, ctypes.c_size_t(len(stream)), out, ctypes.byref(olen), None)
    if r != 0 or olen.value != size:
        raise RuntimeError(f'lzo1x_decompress_safe: {r}, {olen.value} of {size} bytes')
    return out.raw


def parse(blob):
    """-> (header bytes, [(type, flash, data)]) with every size and CRC checked"""
    if blob[:4] != b'HTFW' or struct.unpack_from('<I', blob, 8)[0] != len(blob):
        raise ValueError('not an HTFW image, or size field wrong')
    n, comp = blob[0x22], blob[0x21]
    base = HDR + n * ENT
    if comp == 1:
        size = struct.unpack_from('<I', blob, base)[0]
        if size != struct.unpack_from('<I', blob, 0x24)[0]:
            raise ValueError('uncompressed size disagrees with the header')
        py, end = lzo1x_decode.dec(blob, base + 4)
        payload = lzo_decompress(blob[base + 4:], size) if _lzo is not None else py
        if py != payload or end != len(blob) or len(payload) != size:
            raise ValueError('the two LZO decoders disagree, or the stream does not end at the end of the file')
    elif comp == 0:
        payload = blob[base:]
        if len(payload) != struct.unpack_from('<I', blob, 0x24)[0]:
            raise ValueError('payload length field wrong')
    else:
        raise ValueError(f'unknown compression flag {comp}')
    secs, cursor = [], 0
    for i in range(n):
        crc, pad, typ, flash, off, ln = struct.unpack_from('<HBBIII', blob, HDR + i * ENT)
        data = payload[off:off + ln]
        if off != cursor or len(data) != ln or stored_crc(data) != crc or pad:
            raise ValueError(f'section {i} (0x{typ:02x}): offset, length or CRC wrong')
        secs.append((typ, flash, data))
        cursor += ln
    if cursor != len(payload):
        raise ValueError('payload longer than its sections')
    return blob[:HDR], secs


def build(header, secs, compress):
    table, payload = bytearray(), bytearray()
    for typ, flash, data in secs:
        table += struct.pack('<HBBIII', stored_crc(data), 0, typ, flash, len(payload), len(data))
        payload += data
    h = bytearray(header)
    h[0x21] = 1 if compress == 'lzo' else 0
    h[0x22] = len(secs)
    struct.pack_into('<I', h, 0x24, len(payload))
    body = struct.pack('<I', len(payload)) + lzo_compress(bytes(payload)) if compress == 'lzo' else bytes(payload)
    out = bytearray(h) + table + body
    struct.pack_into('<I', out, 8, len(out))
    struct.pack_into('<H', out, 4, stored_crc(out[6:]))      # last: covers everything after itself
    return bytes(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('original')
    ap.add_argument('out', nargs='?')
    ap.add_argument('--sec', action='append', default=[], help='TYPE=file, e.g. 0x62=sec_62_vfx.bin')
    ap.add_argument('--only', help='section types to keep, in image order, e.g. 0x63,0x62')
    ap.add_argument('--compress', choices=('lzo', 'none'), default='lzo')
    ap.add_argument('--selftest', action='store_true')
    a = ap.parse_args()

    blob = Path(a.original).read_bytes()
    if not hashlib.sha256(blob).hexdigest().startswith(ORIG_SHA256):
        sys.exit('not the original Valeton GP-50 V1.1.0 image')
    header, secs = parse(blob)
    if a.selftest:
        again = build(header, secs, 'lzo')
        print('rebuild of the original from its own sections:', 'byte-identical' if again == blob else 'DIFFERENT')
        sys.exit(0 if again == blob else 1)

    repl = {}
    for s in a.sec:
        t, f = s.split('=', 1)
        repl[int(t, 0)] = Path(f).read_bytes()
    known = {t for t, _, _ in secs}
    if set(repl) - known:
        sys.exit('unknown section type in --sec')
    new = [(t, fl, repl.get(t, d)) for t, fl, d in secs]
    if a.only:
        keep = [int(x, 0) for x in a.only.split(',')]
        if set(keep) - known:
            sys.exit('unknown section type in --only')
        new = [s for s in new if s[0] in keep]
        if [s[0] for s in new] != [t for t in [s[0] for s in secs] if t in keep]:
            sys.exit('--only must follow the original order')
    out = build(header, new, a.compress)

    # check the result independently of how it was built
    h2, s2 = parse(out)
    assert struct.unpack_from('<H', out, 4)[0] == stored_crc(out[6:]), 'header CRC wrong'
    assert h2[:4] == header[:4] and h2[6:8] == header[6:8] and h2[0x0C:0x21] == header[0x0C:0x21], 'header fields changed'
    for (t, fl, d), (t2, fl2, d2) in zip(new, s2):
        assert (t, fl, d) == (t2, fl2, d2), f'section 0x{t:02x} differs after the round trip'
    orig = {t: d for t, _, d in secs}
    Path(a.out).write_bytes(out)
    print(f'{a.out}: {len(out)} bytes, compression {a.compress}, sha256 {hashlib.sha256(out).hexdigest()}')
    for t, fl, d in s2:
        state = 'replaced' if t in repl else 'original'
        same = 'identical to the original' if d == orig[t] else f'changed ({len(orig[t]):#x} -> {len(d):#x} bytes)'
        print(f'  0x{t:02x} at 0x{fl:08x}: {len(d):#9x} bytes, crc {stored_crc(d):04x}, {state}, {same}')


if __name__ == '__main__':
    main()
