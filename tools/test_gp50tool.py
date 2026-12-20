#!/usr/bin/env python3
"""Tests of gp50tool.py against the fake pedal of test_gp5tool (vendor/: the GP-5 loader protocol as observed on a GP-5) and the
GP-50 image in work/release. No device, nothing outside this repository. Run: python3 -I tools/test_gp50tool.py"""
import io, os, struct, sys, tempfile, unittest
from contextlib import redirect_stdout
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
VENDOR = HERE / "vendor"
sys.path[:0] = [str(HERE), str(VENDOR)]
import gp50tool, gp5tool, build_htfw_gp50                     # noqa: E402
import test_gp5tool as T                                      # noqa: E402
# the VFX tests need the spec's tools/ (a reference download, not in the repository): VFX_SPEC_TOOLS=<clone>/tools
SPEC = os.environ.get("VFX_SPEC_TOOLS", "")
HAVE_SPEC = os.path.isfile(os.path.join(SPEC, "transport.py"))
if HAVE_SPEC:
    sys.path.insert(0, SPEC)
    import transport                                          # noqa: E402



class GP50Pedal(T.FakePedal):
    """OpenGP5's fake pedal under the GP-50's port name (Linux mido name; the loader's real name is not known)."""
    def names(self):
        return ["GP-50:GP-50 MIDI 1 20:0"] if self.present else []


class GP5AndGP50(GP50Pedal):
    """A GP-5 and a GP-50 connected together: only the GP-50 may be used."""
    def names(self):
        return ["GP-5:GP-5 MIDI 1 16:0"] + super().names()

    def open(self, name):
        assert "GP-50" in name, "opened the GP-5"
        return T.FakeLink(self)


FULL = ROOT / "work/release/GP-50 V1.1.0 VFX.bin"
# Valeton's original image: not in the repository (the vendor's firmware). Set GP50_ORIG_BIN to run the test.
ORIG = Path(os.environ.get("GP50_ORIG_BIN") or ROOT / "Valeton GP-50 V1.1.0.bin")
NEED_ORIG = unittest.skipUnless(ORIG.is_file(), "needs Valeton's original image (GP50_ORIG_BIN); not in the repository")


def run(argv, pedal):
    gp50tool.MidiPorts = lambda: pedal
    out = io.StringIO()
    with redirect_stdout(out):
        rc = gp50tool.main(argv)
    return rc, out.getvalue()


@unittest.skipUnless(FULL.is_file(), "needs work/release/GP-50 V1.1.0 VFX.bin (generated, see README 'Generated files')")
class Flash(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        T.fast()
        cls.secs = {t: d for t, _, d in build_htfw_gp50.parse(FULL.read_bytes())[1]}
        cls.tmp = tempfile.mkdtemp()

    def log(self):
        return os.path.join(self.tmp, "%s.log" % self.id().split(".")[-1])

    def test_check_defaults_to_dsp_and_app(self):
        rc, out = run(["check", str(FULL)], GP50Pedal())
        self.assertEqual(rc, 0)
        self.assertIn("dsp      0x63", out); self.assertIn("app      0x62", out)
        self.assertNotIn("presets", out.split("Will overwrite:")[1].split("Not written")[0])

    def test_unknown_image_is_refused(self):
        p = os.path.join(self.tmp, "x.bin")
        b = bytearray(FULL.read_bytes()); b[0x30] ^= 1
        open(p, "wb").write(b)
        rc, _ = run(["check", p], GP50Pedal())
        self.assertEqual(rc, 2)

    def test_no_loader_jump_without_the_flag(self):
        pedal = GP50Pedal(mode=gp5tool.MODE_STOCK)
        rc, _ = run(["flash", str(FULL), "--yes", "--log", self.log()], pedal)
        self.assertEqual(rc, 2)
        self.assertEqual(pedal.sent_cmds, [b"\x12\x30"])          # only the state query was sent
        self.assertEqual(pedal.written, {})

    def test_flash_with_loader_jump(self):
        pedal = GP50Pedal(mode=gp5tool.MODE_STOCK, after=gp5tool.MODE_STOCK)
        rc, out = run(["flash", str(FULL), "--yes", "--allow-loader-jump", "--log", self.log()], pedal)
        self.assertEqual(rc, 0, out)
        self.assertIn(b"\x11\x6f", pedal.sent_cmds)
        self.assertEqual(set(pedal.written), {0x63, 0x62})
        self.assertEqual(pedal.written[0x63], self.secs[0x63])
        self.assertEqual(pedal.written[0x62], self.secs[0x62])
        self.assertTrue(pedal.ended)
        log = open(self.log()).read()
        self.assertIn("> ", log); self.assertIn("< ", log)

    def test_already_in_update_mode_needs_no_jump(self):
        pedal = GP50Pedal(mode=gp5tool.MODE_LOADER, after=gp5tool.MODE_STOCK)
        rc, out = run(["flash", str(FULL), "--yes", "--sections", "dsp", "--log", self.log()], pedal)
        self.assertEqual(rc, 0, out)
        self.assertNotIn(b"\x11\x6f", pedal.sent_cmds)
        self.assertEqual(set(pedal.written), {0x63})
        self.assertIn("WARNING", out)

    def test_a_gp5_alongside_is_ignored(self):
        pedal = GP5AndGP50(mode=gp5tool.MODE_LOADER, after=gp5tool.MODE_STOCK)
        rc, out = run(["flash", str(FULL), "--yes", "--log", self.log()], pedal)
        self.assertEqual(rc, 0, out)
        self.assertIn("GP-50:GP-50 MIDI 1", out)
        self.assertEqual(set(pedal.written), {0x63, 0x62})

    def test_only_a_gp5_connected(self):
        pedal = T.FakePedal(mode=gp5tool.MODE_LOADER)
        rc, _ = run(["flash", str(FULL), "--yes", "--log", self.log()], pedal)
        self.assertEqual(rc, 2)
        self.assertEqual(pedal.sent_cmds, [])                     # nothing sent to the GP-5

    @NEED_ORIG
    def test_original_restores_everything(self):
        pedal = GP50Pedal(mode=gp5tool.MODE_LOADER, after=gp5tool.MODE_STOCK)
        rc, out = run(["flash", str(ORIG), "--yes", "--sections", "all", "--log", self.log()], pedal)
        self.assertEqual(rc, 0, out)
        orig = {t: d for t, _, d in build_htfw_gp50.parse(ORIG.read_bytes())[1]}
        self.assertEqual(pedal.written, orig)

    def test_stalled_erase_reports_nothing_written(self):
        pedal = GP50Pedal(mode=gp5tool.MODE_LOADER, stall_begin=True)
        rc, _ = run(["flash", str(FULL), "--yes", "--log", self.log()], pedal)
        self.assertEqual(rc, 2)
        self.assertEqual(pedal.written, {})
        self.assertIn("ERROR", open(self.log()).read())


class VfxPedal:
    """A running patched app: answers the 12 30 query and the VFX info command."""
    def __init__(self, answer=True): self.answer, self.q = answer, []
    def names(self): return ["GP-50:GP-50 MIDI 1 20:0"]
    def open(self, name): return self
    def send(self, raw):
        if raw[1] != 0x7F:
            self.q.append(gp5tool.build_sysex(1, 0, b"\x11\x30\x01\x00")); return
        if not self.answer: return
        total, off, seq, idx = transport.frame_fields(raw)
        self.q.append(transport.ack_frame(seq))
        slots = [(1, False, 0x10000, 0x7F000002, "mod", "TestFX")] + [(n, True, 0x10000, 0, None, "") for n in range(2, 9)]
        args = transport.info_reply("gp50", 1, slots)
        self.q += transport.packetize(transport.message(3, 0x1003, args), 1)
    def recv(self, timeout): return self.q.pop(0) if self.q else None
    def flush(self): pass
    def close(self): pass


@unittest.skipUnless(HAVE_SPEC, "needs VFX_SPEC_TOOLS (tools/ of the VFX spec repository; a reference, not in the repository)")
class VfxInfo(unittest.TestCase):
    def test_patched_app(self):
        rc, out = run(["vfx-info"], VfxPedal())
        self.assertEqual(rc, 0)
        self.assertIn("target gp50, 8 slots", out)
        self.assertIn("slot 1: id 0x7f000002, block 6, TestFX", out)
        self.assertIn("slot 8: empty", out)

    def test_original_app(self):
        rc, out = run(["vfx-info"], VfxPedal(answer=False))
        self.assertEqual(rc, 1)
        self.assertIn("without the VFX patch", out)


if __name__ == "__main__":
    unittest.main(verbosity=2)
