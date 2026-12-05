#!/usr/bin/env python3
"""gp50tool: check and flash Valeton GP-50 images (V1.1.0 and the VFX build) over USB-MIDI, with OpenGP5's gp5tool.

    gp50tool.py check   <image.bin> [--sections dsp,app]   what would be written; sends nothing
    gp50tool.py status                                      is a GP-50 connected, and in which mode (query 12 30 only)
    gp50tool.py flash   <image.bin> [--sections dsp,app] [--allow-loader-jump] [--yes] [--log FILE]
    gp50tool.py vfx-info                                    VFX command 0x1003 (read-only): only a patched app answers

An adaptation of gp5tool.py (../OpenGP5/tools), not a copy: the update protocol, the waits, the retries and the
loader handling are gp5tool's own `flash()`, unchanged; the ports are gp5tool's `MidiPorts` (mido). What changes:
  - images: GP-50 HTFW with an LZO payload (tools/build_htfw_gp50.py), product "GP-50"; only images whose SHA-256 is
    listed in KNOWN are accepted (--any-image to lift that); sections checked with gp5tool's check_app/check_dsp and
    the GP-50 size limits below;
  - default sections: dsp + app (the two the VFX patch changes), in the image's order;
  - `11 6F` (restart into update mode) is never sent unless --allow-loader-jump is given: without it the pedal must
    already be in update mode (entered by hand) or nothing is sent;
  - every frame sent and received is logged with a timestamp (--log, default work/flash-logs/);
  - after the flash, vfx-info checks the patched app answers.

Verified on the GP-50 (vfx-gp50.md 5.1, probe 1): the SysEx framing and the 12 30 -> 11 30 state query.
NOT verified on the GP-50: 11 6F, the loader's update stream (11 60/61/6E, 19-byte data frames), its port name in
update mode, its waits, END_IMAGE, how to enter update mode by hand, and that the loader survives a bad app.
Needs Python 3.9+ and `pip install mido python-rtmidi`.
"""
import argparse, hashlib, os, struct, sys, time
from pathlib import Path

HERE = Path(__file__).resolve().parent
for p in (HERE, HERE / "vendor", HERE.parents[1] / "OpenGP5" / "tools"):   # side by side (bundle), vendored, or in the tree
    if (p / "gp5tool.py").is_file():
        sys.path.insert(0, str(p)); break
sys.path.insert(0, str(HERE))
import gp5tool                                                  # noqa: E402
from gp5tool import Problem, MidiPorts                          # noqa: E402
import build_htfw_gp50                                          # noqa: E402

# Ports: only a GP-50 on USB. OpenGP5 1.0 (7026746, issue #9) made gp5tool skip "GP-50" on purpose ("GP-5" must not be
# followed by a digit); here it is the other way round: a GP-5 or an OpenGP5 firmware is never taken for the GP-50.
# Works with gp5tool before 1.0 (OPEN_PORT/ANY_PORT substrings) and from 1.0 (is_open_port/is_pedal_port).
# The loader's port name on the GP-50 is NOT known; if it isn't "GP-50", find() won't see the pedal in update mode.
import re                                                       # noqa: E402
GP50_PORT = "GP-50"


def is_gp50_port(n):
    return "Bluetooth" not in n and re.search(re.escape(GP50_PORT) + r"(?!\d)", n) is not None


gp5tool.OPEN_PORT, gp5tool.ANY_PORT = "\0no open firmware on a GP-50\0", GP50_PORT
gp5tool.is_open_port = lambda n: False
gp5tool.is_pedal_port = is_gp50_port

SECTIONS = gp5tool.SECTIONS
NAMES = gp5tool.NAMES
# Largest section written. 0x62: the app runs from 0x10000 + offset; the user presets begin at 0x177000 (map 4.4).
# 0x63: the DSP library is fixed at DSP flash 0x14000 (map 5.6). 0x67/0x66/0x65: Valeton's own lengths.
MAX_LEN = {0x62: 0x177000 - 0x10000, 0x63: 0x10000, 0x67: 0x573E8, 0x66: 0x43FE4, 0x65: 0x2D000}
KNOWN = {
    "0e14f2b0293be233db3da8dc3573bf9135dddc575992055570842433dadae836": "Valeton GP-50 V1.1.0 (original)",
    "2aa877774e7e31025e90cf96454ffdd8cbabe83b5e6109de2dd4bb1e1f8433e7": "GP-50 V1.1.0 + VFX, all sections",
    "0b565eaf87a8bd3f44f24b8be12aa9043e749f00df5661e251df21a1c9ea41ce": "GP-50 V1.1.0 + VFX, dsp + app only",
}
WHERE = {0x62: "control processor flash from 0x10000 (app)", 0x63: "DSP flash from 0x4000 (DSP firmware)",
         0x67: "DSP flash from 0x14000 (DSP module library)", 0x66: "DSP flash from 0x114000 (cab / Tone Clone data)",
         0x65: "control processor flash from 0x190000 (factory presets, app library)"}


def load(path, any_image=False):
    blob = Path(path).read_bytes()
    sha = hashlib.sha256(blob).hexdigest()
    if sha not in KNOWN and not any_image:
        raise Problem("%s is not one of the known GP-50 images (sha256 %s); --any-image to accept it" % (path, sha))
    try:
        header, secs = build_htfw_gp50.parse(blob)
    except Exception as e:
        raise Problem("not a valid GP-50 image: %s" % e)
    if header[0x0C:0x1C].split(b"\0")[0] != b"GP-50":
        raise Problem("the image is not for the GP-50")
    errs = []
    for t, flash, data in secs:
        if t not in NAMES: errs.append("unknown section type 0x%02x" % t); continue
        if len(data) > MAX_LEN[t]: errs.append("%s: %d bytes, more than %d" % (NAMES[t], len(data), MAX_LEN[t]))
    by = {t: d for t, _, d in secs}
    if 0x62 in by: errs += gp5tool.check_app(by[0x62])
    if 0x63 in by: errs += gp5tool.check_dsp(by[0x63])
    if errs:
        raise Problem("the image fails the checks:\n  " + "\n  ".join(errs))
    return sha, [(t, d) for t, _, d in secs]


def choose(sections, names):
    want = [n.strip().lower() for item in (names or ["dsp,app"]) for n in item.split(",") if n.strip()]
    if "all" in want: return list(sections)
    bad = [n for n in want if n not in SECTIONS]
    if bad: raise Problem("unknown section %s (app, dsp, dsp-data, models, presets, all)" % ", ".join(bad))
    have = {t for t, _ in sections}
    miss = [n for n in want if SECTIONS[n] not in have]
    if miss: raise Problem("the image has no %s section" % ", ".join(miss))
    chosen = [(t, d) for t, d in sections if NAMES[t] in want]
    if {t for t, _ in chosen} == {0x62} or {t for t, _ in chosen} == {0x63}:
        print("WARNING: the VFX app and DSP belong together; writing only one of them leaves the pedal without VFX.")
    return chosen


def describe(path, sha, chosen):
    print("%s: %s" % (path, KNOWN.get(sha, "unlisted image (--any-image)")))
    print("Will overwrite:")
    for t, d in chosen:
        packets = (len(d) + 2 + 18) // 19
        print("  %-8s 0x%02x  %8d bytes  crc %04x  -> %s  (%d data packets)"
              % (NAMES[t], t, len(d), build_htfw_gp50.stored_crc(d), WHERE[t], packets))
    print("Not written by this run: the factory loader (0x0-0xFFFF), the user presets (0x177000-0x18FFFF), the "
          "global settings and anything not listed above. What the loader erases around each section is not known.")


class LoggedPorts:
    """gp5tool's MidiPorts, with every frame written to a log."""

    def __init__(self, ports, log):
        self.ports, self.log, self.t0 = ports, log, time.monotonic()
        self.tf = self.t0

    def names(self):
        return self.ports.names()

    def open(self, name):
        self.note("open %s" % name)
        return LoggedLink(self, self.ports.open(name))

    def note(self, s):
        # buffered: a flush per frame costs time over ~240k frames; flush on notes ("#"), errors and about every 0.25 s
        now = time.monotonic()
        self.log.write("%9.3f %s\n" % (now - self.t0, s))
        if s.startswith("#") or now - self.tf > 0.25:
            self.log.flush(); self.tf = now


class LoggedLink:
    def __init__(self, owner, link): self.o, self.l = owner, link
    def send(self, raw): self.o.note("> " + bytes(raw).hex()); self.l.send(raw)
    def recv(self, timeout):
        # gp5tool's MidiLink.recv sleeps 0.5 ms between polls, but time.sleep(0.0005) lasts ~15.6 ms on Windows: with one
        # ack per 19-byte packet (~120k packets) that alone is ~40 min. The acks come 2-6 ms after each frame
        # (Valeton Suite capture), so poll without sleeping for the first 50 ms and only then fall back to 1 ms sleeps.
        start = time.monotonic(); end = start + timeout; spin = start + 0.05
        while True:
            r = self.l.recv(0)                      # one pass over the pending messages, no sleep
            if r is not None:
                self.o.note("< " + bytes(r).hex()); return r
            t = time.monotonic()
            if t >= end: return None
            time.sleep(0 if t < spin else 0.001)
    def flush(self): self.l.flush()
    def close(self): self.o.note("close"); self.l.close()


def cmd_check(a):
    sha, secs = load(a.image, a.any_image)
    describe(a.image, sha, choose(secs, a.sections))
    return 0


def cmd_status(a):
    name, mode = gp5tool.find(MidiPorts())
    if name is None: print("No GP-50 found on USB."); return 1
    print("GP-50 on '%s': %s" % (name, mode))
    return 0


def fast_timing():
    """Waits taken from the Valeton Suite's own flash (captures/FlashFirmware_Original_V1.1.0.pcapng): it starts the next
    section ~0.1 s after the previous one ends and sends the first data frame right after BEGIN's ack (the ack itself
    comes after the erase). gp5tool's 10 s + 1.5 s per section are not needed. Ack timeouts are unchanged."""
    gp5tool.Timing.settle = 0.3
    gp5tool.Timing.begin_settle = 0.3
    if sys.platform == "win32":                     # 1 ms timer: makes every sleep() in the process honest
        try:
            import ctypes; ctypes.windll.winmm.timeBeginPeriod(1)
        except Exception:
            pass


def cmd_flash(a):
    sha, secs = load(a.image, a.any_image)
    chosen = choose(secs, a.sections)
    describe(a.image, sha, chosen)
    fast_timing()
    ports = MidiPorts()
    name, mode = gp5tool.find(ports)
    if name is None: raise Problem("no GP-50 found on USB")
    print("Pedal on '%s': %s" % (name, mode))
    if mode != gp5tool.MODE_LOADER and not a.allow_loader_jump:
        raise Problem("the pedal is not in update mode. Nothing was sent. Either put it in update mode by hand, or "
                      "pass --allow-loader-jump to let this tool send 11 6F (restart into the loader; not verified on "
                      "the GP-50).")
    if not a.yes:
        if input("Keep the pedal connected and powered until this finishes. Type GRAVAR to start: ").strip() != "GRAVAR":
            print("Nothing sent."); return 1
    logp = Path(a.log) if a.log else HERE.parent / "work" / "flash-logs" / time.strftime("flash-%Y%m%d-%H%M%S.log")
    logp.parent.mkdir(parents=True, exist_ok=True)
    print("Log: %s" % logp)
    t0, last = time.monotonic(), [0]

    def progress(n, i, total):
        pct = 100 * i // total
        if pct // 5 != last[0] // 5 or i == total: print("  %s %3d%%  (%.0f s)" % (n, pct, time.monotonic() - t0), flush=True)
        last[0] = pct

    with open(logp, "w") as log:
        log.write("image %s sha256 %s sections %s\n" % (a.image, sha, ",".join(NAMES[t] for t, _ in chosen)))
        lp = LoggedPorts(ports, log)
        try:
            mode = gp5tool.flash(lp, chosen, lambda s: (print(s, flush=True), lp.note("# " + s)), progress)
        except Problem as e:
            lp.note("# ERROR " + str(e).replace("\n", " | "))
            raise
    print("Done in %.0f s; the pedal is now: %s" % (time.monotonic() - t0, mode or "not back on USB yet"))
    if mode == gp5tool.MODE_STOCK:
        print("Next, read-only: gp50tool.py vfx-info")
    return 0


# ---- VFX transport (vfx-guitar-plugin-spec spec/08), only to read 0x1003
def crc8_31(data):
    c = 0
    for b in data:
        c ^= b
        for _ in range(8): c = ((c << 1) ^ 0x31) & 0xFF if c & 0x80 else (c << 1) & 0xFF
    return c


def vfx_frames(msg, seq):
    out = []
    for idx, off in enumerate(range(0, len(msg), 119)):
        part = msg[off:off + 119]
        body = bytes(sum(([len(msg) >> (7 * i) & 0x7F] for i in range(3)), []) +
                     sum(([off >> (7 * i) & 0x7F] for i in range(3)), []) + [seq & 0x7F, idx & 0x7F] +
                     sum(([b >> 4, b & 15] for b in part), []))
        out.append(bytes([0xF0, 0x7F, crc8_31(body) & 0x7F]) + body + b"\xf7")
    return out


def vfx_message(cmd, args=b"", p=3):
    rest = bytes([p, cmd >> 12 & 0xFF]) + struct.pack("<HHH", cmd, cmd, len(args)) + args
    return bytes([1, crc8_31(rest)]) + struct.pack("<H", len(rest)) + rest      # message CRC: poly 0x31 too


def cmd_vfx_info(a):
    ports = MidiPorts()
    name, mode = gp5tool.find(ports)
    if name is None: raise Problem("no GP-50 found on USB")
    link = ports.open(name)
    try:
        link.flush()
        for f in vfx_frames(vfx_message(0x1003), 9):
            link.send(f)
        got, total, acked, end = bytearray(), None, False, time.monotonic() + 5
        while time.monotonic() < end:
            r = link.recv(max(0.0, end - time.monotonic()))
            if r is None: break
            if len(r) < 12 or r[1] != 0x7F or crc8_31(r[3:-1]) & 0x7F != r[2]: continue
            t = r[3] | r[4] << 7 | r[5] << 14
            off = r[6] | r[7] << 7 | r[8] << 14
            if t == 0: acked = True; continue
            data = bytes((r[11 + 2 * i] << 4) | r[12 + 2 * i] for i in range((len(r) - 12) // 2))
            if off != len(got): continue
            got += data; total = t
            if len(got) >= total: break
    finally:
        link.close()
    if not acked and not got:
        print("No answer to the VFX query: the pedal runs an app without the VFX patch (or the patch did not start)."); return 1
    print("acknowledged: %s; reply: %d bytes" % (acked, len(got)))
    if len(got) >= 12 + 24:
        ia = got[12:]
        proto, abi = struct.unpack_from("<HH", ia, 0)
        tgt = ia[4:20].split(b"\0")[0].decode(errors="replace")
        nslots = struct.unpack_from("<H", ia, 20)[0]
        print("protocol %d, ABI %d, target %s, %d slots" % (proto, abi, tgt, nslots))
        for i in range(nslots):
            s = ia[24 + 40 * i:24 + 40 * (i + 1)]
            if len(s) < 40: break
            slot, empty, room, eid = struct.unpack_from("<HHII", s, 0)
            print("  slot %d: %s" % (slot, "empty (%d bytes)" % room if empty else
                                    "id 0x%08x, block %d, %s" % (eid, s[12], s[16:40].split(b"\0")[0].decode(errors="replace"))))
    return 0


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("check"); c.add_argument("image"); c.add_argument("--sections", action="append")
    c.add_argument("--any-image", action="store_true"); c.set_defaults(fn=cmd_check)
    s = sub.add_parser("status"); s.set_defaults(fn=cmd_status)
    f = sub.add_parser("flash"); f.add_argument("image"); f.add_argument("--sections", action="append")
    f.add_argument("--allow-loader-jump", action="store_true", help="may send 11 6F (restart into update mode)")
    f.add_argument("--any-image", action="store_true"); f.add_argument("--yes", action="store_true")
    f.add_argument("--log"); f.set_defaults(fn=cmd_flash)
    v = sub.add_parser("vfx-info"); v.set_defaults(fn=cmd_vfx_info)
    a = ap.parse_args(argv)
    try:
        return a.fn(a)
    except (Problem, FileNotFoundError) as e:
        print("ERROR: %s" % e, file=sys.stderr); return 2


if __name__ == "__main__":
    sys.exit(gp5tool.guarded(main, sys.argv[1:]))
