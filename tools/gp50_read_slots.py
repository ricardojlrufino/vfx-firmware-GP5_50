#!/usr/bin/env python3
"""Read the user IR list (0x12 0x20) and the NAM/SnapTone list (0x12 0x24) from a connected GP-50. READ ONLY.

  python3 -I tools/gp50_read_slots.py [--out work/gp50-v1.1.0/dump] [--port SUBSTR] [--dry-run]

Protocol (from ho-tone-assistant-pedals/plugins/valeton-gp5-50/src/protocol/frame.ts and sync.ts):
  BUF  = [crc8, total, index, len, payload...]  (payload <= 19 bytes), crc = CRC-8 poly 0x07 over BUF[1:]
  wire = F0, each BUF byte as two nibbles (high first), F7
  request [0x12, sel]; the reply payload starts with the echo [0x12, sel].
  0x20: [12 20][20 flags: 0 = loaded][20 x name16]      0x24: [12 24][80 flags][80 x name16]
Only these two read requests are ever sent. Needs `pip install mido python-rtmidi`.
Saves the reassembled replies as slots_0x20.bin / slots_0x24.bin (what emu/run_app.py loads) and a JSON summary."""
import argparse, json, sys, time
from pathlib import Path

READS = {0x20: ('user IR', 20), 0x24: ('SnapTone / NAM', 80)}


def crc8(data):
    crc = 0
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = ((crc << 1) ^ 0x07) & 0xff if crc & 0x80 else (crc << 1) & 0xff
    return crc


def packetize(payload):
    total = max(1, -(-len(payload) // 19))
    out = []
    for i in range(total):
        part = list(payload[i * 19:(i + 1) * 19])
        buf = [0, total, i, len(part)] + part
        buf[0] = crc8(buf[1:])
        out.append([0xf0] + [n for b in buf for n in (b >> 4, b & 15)] + [0xf7])
    return out


def parse(msg):
    m = list(msg)
    if m and m[0] == 0xf0: m = m[1:]
    if m and m[-1] == 0xf7: m = m[:-1]
    if len(m) < 8 or len(m) % 2 or any(x > 15 for x in m):
        return None
    buf = [(m[i] << 4) | m[i + 1] for i in range(0, len(m), 2)]
    pl = buf[4:]
    if buf[0] != crc8(buf[1:]) or buf[3] != len(pl):
        return None
    return buf[1], buf[2], bytes(pl)


def read(inp, out, sel, timeout=4.0, retries=1):
    for attempt in range(retries + 1):
        while inp.poll() is not None: pass                         # drain
        for f in packetize([0x12, sel]): out.send(__import__('mido').Message('sysex', data=f[1:-1]))
        parts, t0 = {}, time.time()
        while time.time() - t0 < timeout:
            msg = inp.poll()
            if msg is None:
                time.sleep(0.005); continue
            if msg.type != 'sysex': continue
            r = parse([0xf0] + list(msg.data) + [0xf7])
            if not r: continue
            total, idx, pl = r
            parts[idx] = pl
            if len(parts) == total or total <= 1:
                data = b''.join(parts[i] for i in sorted(parts))
                if data[:2] == bytes((0x12, sel)) and len(data) > 2:
                    time.sleep(0.2)                                  # the pedal ignores back-to-back requests
                    return data
                parts = {}
        time.sleep(0.4)
    raise SystemExit('no reply to read 0x%02x' % sel)


def decode(sel, data):
    n = READS[sel][1]
    return [{'slot': i, 'loaded': data[2 + i] == 0, 'name': data[2 + n + i * 16:2 + n + i * 16 + 16].split(b'\0')[0].decode('latin1')}
            for i in range(n) if 2 + n + i * 16 + 16 <= len(data)]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out', default=str(Path(__file__).resolve().parents[1] / 'work/gp50-v1.1.0/dump'))
    ap.add_argument('--port', default='GP-50')
    ap.add_argument('--dry-run', action='store_true', help='print the two request frames and exit (sends nothing)')
    a = ap.parse_args()
    if a.dry_run:
        for sel in READS: print('read 0x%02x:' % sel, ' '.join('%02X' % b for f in packetize([0x12, sel]) for b in f))
        return
    import mido
    ins = [n for n in mido.get_input_names() if a.port in n]
    outs = [n for n in mido.get_output_names() if a.port in n]
    if not ins or not outs: sys.exit('no MIDI port containing %r (in: %s, out: %s)' % (a.port, mido.get_input_names(), mido.get_output_names()))
    out_dir = Path(a.out); out_dir.mkdir(parents=True, exist_ok=True)
    summary = {}
    with mido.open_input(ins[0]) as inp, mido.open_output(outs[0]) as out:
        for sel, (label, n) in READS.items():
            data = read(inp, out, sel)
            (out_dir / ('slots_0x%02x.bin' % sel)).write_bytes(data)
            summary[label] = decode(sel, data)
            print('%s: %d bytes, %d loaded' % (label, len(data), sum(s['loaded'] for s in summary[label])))
    (out_dir / 'slots.json').write_text(json.dumps(summary, indent=1))
    print('saved to', out_dir)


if __name__ == '__main__':
    main()
