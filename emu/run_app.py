#!/usr/bin/env python3
"""Run the GP-50 app (sec_62.bin) on the NDS32 core, from the reset vector.

What is modelled so far (everything else logs once per MMIO address and reads as 0):
  * memory: 2 MB flash image at 0x0 (app @0x10000, factory data @0x190000, rest erased = 0xFF),
    304 KB RAM at 0x20000000, peripherals window 0x40000000.
  * SPI-flash *driver* by high-level emulation (init/read/program/erase hooks) on that image.
  * busy-wait delays return immediately (virtual time).
  * interrupts are delivered by the core (IVIC, vector 9+n); no timer model yet.
Execution stops on an unknown instruction, a memory fault, the budget, or a polling loop."""
import sys, argparse
from pathlib import Path
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from nds32 import CPU

ROOT = HERE.parent
FW62 = ROOT / 'work/gp50-v1.1.0/sec_62.bin'
FW65 = ROOT / 'work/gp50-v1.1.0/sec_65.bin'
DUMP_DIR = ROOT / 'work/gp50-v1.1.0/dump'          # optional: replies of tools/gp50_read_slots.py (slots_0x20.bin / slots_0x24.bin)
FW66 = ROOT / 'work/gp50-v1.1.0/sec_66.bin'     # DSP-side data (DSP flash 0x114000): cab / Tone Clone records
FLASH_SIZE = 0x200000
APP_FLASH, DATA_FLASH = 0x10000, 0x190000
RAM_BASE, RAM_SIZE = 0x20000000, 0x4c000
PERIPH_BASE, PERIPH_SIZE = 0x40000000, 0x10000000
LCD_W, LCD_H = 160, 128
TICK_INSTR = 20_000                 # virtual time: 1 ms of guest time = 20k instructions
TIMER1 = 0x4002B000                 # 1 ms system tick (IRQ 0): ctrl bit0 run, bit12 period irq, bit13 write-1 = ack
GP = 0x20011658                      # value loaded by the reset code

# flash-driver globals (gp-relative, filled by the real init 0x11734)
G_MFR, G_ID, G_MODE, G_SIZE = GP + 0x9c90, GP + 0x9c91, GP + 0x9c93, GP + 0x9c98

# Peripheral read values that unblock polling loops (address -> value). Grown by iteration.
NO_AUTO = {0x40021008, 0x40021024}     # clock dividers: all-ones would be wrong (divide by zero)
DEFAULT_READS = {0x40003014: 0x4000,  # LCD SPI master status: bit14 TX has room, bit4 busy=0
    
    0x40032034: 0xffffffff, 0x4002105c: 0xffffffff, 0x4002800c: 0xffffffff,   # ready flags polled during boot
    0x40023010: 0x2,      # efuse/ID block: bit1 = done
    0x40021078: 0x1,      # clock block: PLL locked (nonzero)
    0x40026034: 0x1,      # audio PLL lock (bit0)
}

STATUS = {0: 'budget', 1: 'stop', 2: 'unknown-insn', 3: 'memory-fault', 4: 'irq', 5: 'arith', 6: 'wfi (idle)'}


class Machine:
    def __init__(self, quiet=False):
        self.cpu = c = CPU()
        self.quiet = quiet
        flash = bytearray(b'\xff' * FLASH_SIZE)
        for path, base in ((FW62, APP_FLASH), (FW65, DATA_FLASH)):
            d = path.read_bytes()
            flash[base:base + len(d)] = d
        c.map(0, FLASH_SIZE, rom=False, data=bytes(flash))
        c.map(RAM_BASE, RAM_SIZE)
        c.map(0x80000000, 0x4000)         # TLB window 0x80000000 -> phys 0x2004c000 (BT exchange memory); not aliased here
        c.map_mmio(PERIPH_BASE, PERIPH_SIZE, self._mmio_read, self._mmio_write)
        c.enable_irq(True)
        self.regs = {}            # last written value per MMIO address
        self.seen = {}            # (kind, addr) -> count
        self.reg_values = dict(DEFAULT_READS)
        self.hooks_called = {}
        self.stuck = False
        self.last_reads = []
        self.mmio_reads = 0
        self.ticks = 0
        self.battery_v = 3.9
        self.pedal_adc = 0
        self.force_start = False
        self.fb = bytearray(LCD_W * LCD_H * 2)
        self.flushes = 0
        self.last_flush = None
        self.quiet_console = False
        self.next_tick = TICK_INSTR
        self.pc_samples = []
        self.keys = set()                 # pressed keys: 'DRUM','EXIT','GLOBAL','SAVE','FS1','FS2','PARA'
        self.enc = {n: {'idx': 0, 'queue': []} for n in ('M', 'R', 'L', 'PARA')}
        self.press_tick, self.pending_release = {}, {}
        self.leds = (0, 0)                # last shift-register output bytes (LED bits)
        self.scan_div = 12                # ticks (ms) each quadrature phase is held (key scan runs every 10 ms)
        self._scans = 0
        self._install_hooks()

    # -- MMIO -------------------------------------------------------------
    def _log(self, kind, addr, size, val):
        k = (kind, addr)
        n = self.seen.get(k, 0)
        self.seen[k] = n + 1
        if n == 0 and not self.quiet:
            print(f'  [mmio {kind} {size}] {addr:#010x} = {val:#x}  pc={self.cpu.pc:#x}')

    # -- input (keyboard -> pins) ------------------------------------------
    PIN_KEYS = {'DRUM': 6, 'EXIT': 7, 'GLOBAL': 12, 'SAVE': 13, 'FS1': 14, 'FS2': 15}
    ENC_PINS = {'M': 0, 'R': 2, 'L': 4}          # shift-register pins (A, B = pin, pin+1)
    RING = [(1, 1), (0, 1), (0, 0), (1, 0)]      # Gray ring, detent = (1,1)

    MIN_HOLD_MS = 80                  # key scan is 10 ms + debounce: a shorter tap would never be seen by the firmware

    def press(self, key):
        self.keys.add(key)
        self.press_tick[key] = self.ticks
        self.pending_release.pop(key, None)

    def release(self, key):
        due = self.press_tick.get(key, -10**9) + self.MIN_HOLD_MS
        if key in self.keys and self.ticks < due:
            self.pending_release[key] = due       # quick tap: keep it down until the minimum hold time
        else:
            self.keys.discard(key)

    def turn(self, name, direction, clicks=1):
        q = self.enc[name]['queue']
        q += [direction] * (4 * clicks)

    def _enc_bits(self, name):
        e = self.enc[name]
        return self.RING[e['idx']]

    def _step_encoders(self):
        for e in self.enc.values():
            if e['queue']:
                e['idx'] = (e['idx'] + e['queue'].pop(0)) % 4

    def _scan_inputs(self):
        word = 0xFFFF
        for k, p in self.PIN_KEYS.items():
            if k in self.keys:
                word &= ~(1 << p)
        for n, p in self.ENC_PINS.items():
            a, b = self._enc_bits(n)
            word = (word & ~(3 << p)) | (a << p) | (b << (p + 1))
        return word

    def _gpio_in(self, addr):
        if addr == 0x40010000:                   # port A in: bit15 = PARA push (0 = pressed)
            return 0xFFFFFFFF & ~(0x8000 if 'PARA' in self.keys else 0)
        if addr == 0x40010030:                   # port B in: bits 2,3 = PARA quadrature
            a, b = self._enc_bits('PARA')
            return 0xFFFFFFF3 | (a << 2) | (b << 3)
        return None

    def _mmio_read(self, addr, size):
        v = self._gpio_in(addr)
        if v is None:
            v = self.reg_values.get(addr, self.regs.get(addr, 0))
        self.last_reads = (self.last_reads + [addr])[-6:]
        self.mmio_reads += 1
        self._log('R', addr, size, v)
        return v

    def _mmio_write(self, addr, size, val):
        if addr == TIMER1 and val & 0x2000:       # acknowledge the period interrupt
            self.cpu.clear_irq(0)
            val &= ~0x2000
        self.regs[addr] = val
        self._log('W', addr, size, val)

    # -- hooks ------------------------------------------------------------
    def hook(self, addr, fn, name):
        def wrapped(cpu):
            self.hooks_called[name] = self.hooks_called.get(name, 0) + 1
            fn(cpu)
        self.cpu.hook(addr, wrapped)

    def _install_hooks(self):
        c = self.cpu
        # virtual time: busy-wait delays return immediately (the hook returns through lp)
        self.hook(0x10124, lambda cpu: None, 'delay_us')        # SDK ROM-side helper
        self.hook(0x12246, lambda cpu: None, 'delay_ms')        # busy-wait loops scaled by the PLL clock
        self.hook(0x12296, lambda cpu: None, 'delay_us2')

        self.console = bytearray()

        def sys_write(cpu):                       # 0xd3894: newlib _write(fd, buf, len) = 'break #0x7f24' stub
            buf, n = cpu.r[1], cpu.r[2]
            data = cpu.read_bytes(buf, n)
            self.console += data
            if not self.quiet_console:
                sys.stdout.write('[fw] ' + data.decode('latin-1').replace('\r', ''))
                sys.stdout.flush()
            cpu.r[0] = n
        self.hook(0xd3894, sys_write, 'sys_write')

        # DSP-link watchdog: reboots after >10 polls without a reply from the (unmodelled) DSP/BT link
        self.hook(0x4699c, lambda cpu: None, 'dsp_watchdog')
        self._dsp_list_hooks()

        # LCD: lv flush_cb (0x40786) hands the area + RGB565 pixels to 0x48722(x1,x2,y1,y2,color_p)
        def lcd_blit(cpu):
            x1, x2, y1, y2, p = cpu.r[0] & 0xffff, cpu.r[1] & 0xffff, cpu.r[2] & 0xffff, cpu.r[3] & 0xffff, cpu.r[4]
            w, h = x2 - x1 + 1, y2 - y1 + 1
            if not (0 <= x1 <= x2 < LCD_W and 0 <= y1 <= y2 < LCD_H):
                return
            data = cpu.read_bytes(p, w * h * 2)
            for row in range(h):
                o = ((y1 + row) * LCD_W + x1) * 2
                self.fb[o:o + w * 2] = data[row * w * 2:(row + 1) * w * 2]
            self.flushes += 1
            self.last_flush = (x1, y1, x2, y2)
        self.hook(0x48722, lcd_blit, 'lcd_blit')

        # DSP link (request/response): never wait for a reply, and report the DSP as present
        def ret(v):
            def f(cpu): cpu.r[0] = v
            return f
        self.hook(0x1574e, ret(0), 'dsp_pending')
        self.hook(0x4692c, ret(1), 'dsp_present')

        # shift register 0x48e72(_, out, in, 2): out[0..1] = LEDs, in[0..1] = keys/encoders (0 = active)
        def shiftreg(cpu):
            out, inp = cpu.r[1], cpu.r[2]
            self.leds = tuple(cpu.read_bytes(out, 2))
            w = self._scan_inputs()
            cpu.write_bytes(inp, bytes((w & 0xff, w >> 8)))
        self.hook(0x48e72, shiftreg, 'shiftreg')

        # LCD SPI master: byte-wise transmit (buf, len) - the pixels are taken at lcd_blit instead
        self.hook(0x63662, lambda cpu: None, 'lcd_spi_tx')

        # startup-mode selector 16fba(flags): force the normal GUI start (2800a) instead of the
        # charger / button-hold modes the unmodelled boot GPIOs would pick
        def start_mode(cpu):                      # replaces the 'jal 16fba' at 4b406 inside the startup routine
            cpu.r[30] = 0x4b40a
            cpu.pc = 0x2800a
        if self.force_start:
            self.hook(0x4b406, start_mode, 'start_mode')

        # ADC channel reader 47fb0(ch): ch3 = battery (adc/1000*scale = volts, shutdown below 3.45 V), ch2 = expression pedal
        def adc_read(cpu):
            ch = cpu.r[0]
            if ch == 3:
                import struct
                scale = struct.unpack('<f', cpu.read_bytes((cpu.r[29] - 0x8bfc) & 0xffffffff, 4))[0]
                cpu.r[0] = int(self.battery_v / scale * 1000) if scale > 0 else 0
            elif ch == 2:
                cpu.r[0] = self.pedal_adc
            else:
                cpu.r[0] = 0
        self.hook(0x47fb0, adc_read, 'adc_read')

        def flash_init(cpu):                      # 0x11734: probes the JEDEC id, sets driver globals
            cpu.write_bytes(G_MFR, bytes([0x85]))             # Puya (OpenGP5 hardware report: 85 60 15)
            cpu.write_bytes(G_ID, bytes([0x60, 0x15]))
            cpu.write_bytes(G_MODE, bytes(4))                  # 1-line read mode
            cpu.write(G_SIZE, 4, FLASH_SIZE)
            cpu.r[0] = 0
        self.hook(0x11734, flash_init, 'flash_init')

        def flash_read(cpu):                      # 0x10f9e(addr, buf, len)
            addr, buf, n = cpu.r[0], cpu.r[1], cpu.r[2]
            if n < 1:
                cpu.r[0] = 0xffffff06
            elif addr + n > FLASH_SIZE:
                cpu.r[0] = 0xffffff0c
            else:
                cpu.write_bytes(buf, cpu.read_bytes(addr, n))
                cpu.r[0] = 0
        self.hook(0x10f9e, flash_read, 'flash_read')

        def flash_program(cpu):                   # 0x11160(addr, buf, len): NOR semantics (AND)
            addr, buf, n = cpu.r[0], cpu.r[1], cpu.r[2]
            if addr + n > FLASH_SIZE:
                cpu.r[0] = 0xffffff0c
                return
            old, new = cpu.read_bytes(addr, n), cpu.read_bytes(buf, n)
            cpu.write_bytes(addr, bytes(a & b for a, b in zip(old, new)))
            cpu.r[0] = 0
        self.hook(0x11160, flash_program, 'flash_program')

        def flash_erase(cpu):                     # 0x114be(kind, index, wait): 0 chip, 1 4K sector, 2 64K block
            kind, idx = cpu.r[0], cpu.r[1]
            if kind == 1:
                base, size = idx << 12, 0x1000
            elif kind == 2:
                base, size = idx << 16, 0x10000
            elif kind == 0:
                base, size = 0, FLASH_SIZE
            else:
                return
            if base + size <= FLASH_SIZE:
                cpu.write_bytes(base, b'\xff' * size)
        self.hook(0x114be, flash_erase, 'flash_erase')

        self.hook(0x110e2, lambda cpu: cpu.__setitem__ if False else setattr_r0(cpu, 1), 'flash_wake')

    # -- guest call scripts ------------------------------------------------
    TRAMP = 0x1ffff0          # unused flash address used as the return point of scripted calls

    def script_task(self, entry, calls, then_sleep=True, loop=False):
        """Replace the task body at `entry` by a sequence of guest calls (func, args...).
        Runs in the task's own context (its stack), then blocks forever with vTaskDelay."""
        queue = list(calls)

        def next_call(cpu):
            if loop and not queue:
                queue.extend(calls)
            if queue:
                fn, *args = queue.pop(0)
                for i, a in enumerate(args):
                    cpu.r[i] = a
                cpu.write_bytes(cpu.r[31], bytes(8))      # stack args 5/6 (xTaskCreate-style calls) read as 0
                cpu.r[30] = entry
                cpu.pc = fn
                self.trace_calls and print(f'  [script] call {fn:#x}{tuple(args)}')
            elif then_sleep:
                cpu.r[0] = 0x7fffffff
                cpu.r[30] = entry
                cpu.pc = 0x5cb88                      # vTaskDelay(forever)
            else:
                cpu.pc = cpu.r[30]
        self.hook(entry, next_call, 'script_entry')

    trace_calls = True

    ISR_TASK = 0x1fff00       # fake flash entry of the task that stands in for the timer-3 ISR
    def start_input(self, prio=4):
        """Key scan task (what MainApp does after the startup routine) + a task that runs the 0.5 ms timer ISR
        (0x558b4: pin snapshot + quadrature decode) once per tick."""
        self.cpu.write_bytes(RAM_BASE + RAM_SIZE - 0x100, b'ISR\0')
        return [(0x15894,), (0x49b16,), (0x5c6d0, self.ISR_TASK, RAM_BASE + RAM_SIZE - 0x100, 0x400, 0, prio, 0)]

    def _dsp_list_hooks(self):
        """DSP answers for the list queries the DSP/BT task (0x46c60) makes at boot: the cab/IR list (0x19990(id), cmd 0x2002,
        ids 0-40) and the Tone Clone list (0x19d42(id), cmd 0x7002, ids 0-79). The records (0x48 bytes) come from sec_66 (DSP flash
        0x114000, records from +0x10: 0-40 cabs, 41-120 Tone Clone) and are stored the way the firmware's reply handlers
        0x19c9a / 0x1a052 do, so the block-4 (CAB) and block-9 (N->S) EFFECT lookups (0x199b0 / 0x19d62) find the names."""
        if not FW66.exists():
            return
        data = FW66.read_bytes()

        def user_names(sel, n):            # reply of 0x12 <sel>: [12 sel][n flags][n x name16]; IR flag 0 = loaded; NAM: real capture shows flag 1 = loaded, 0 = "Empty NN"
            f = DUMP_DIR / ('slots_0x%02x.bin' % sel)
            if not f.exists():
                return {}
            d = f.read_bytes()
            out = {}
            for i in range(n):
                name = d[2 + n + i * 16:2 + n + i * 16 + 16].split(b'\0')[0]
                if name and (sel != 0x20 or d[2 + i] == 0):
                    out[i] = name
            return out
        irs, nams = user_names(0x20, 20), user_names(0x24, 80)

        def query(table, first, count, names, base):
            def f(cpu):
                i = cpu.r[0] & 0xff
                if i < count:
                    rec = bytearray(data[0x10 + (first + i) * 0x48:0x10 + (first + i + 1) * 0x48])
                    rec[0:2] = i.to_bytes(2, 'little')          # reply index (Tone Clone ids restart at 0)
                    if i - base in names:                        # a slot the user filled: real name from the pedal
                        rec[8:24] = names[i - base][:15].ljust(16, b'\0')
                    cpu.write_bytes(table + i * 0x48 + 2, bytes(rec))
                    cpu.write_bytes(table + 1, b'\x01')           # 'has entries' flag set by the handlers
                cpu.r[0] = 0
            return f
        self.hook(0x19990, query(GP - 13780, 0, 41, irs, 21), 'dsp_cab_query')
        self.hook(0x19d42, query(GP - 10824, 41, 80, nams, 0), 'dsp_tone_query')

    def boot_gui(self):
        """Bypass MainApp (BT/DSP heavy): start from reset, run the startup routine + GUI task + input tasks."""
        self.trace_calls = False
        # MainApp also loads the effect library (flash 0x1a0000 -> RAM tables, 0x196d8) before the startup routine
        self.script_task(0x4beae, [(0x196d8, 0x1a0000), (0x4b376,)] + self.start_input())
        self.script_task(self.ISR_TASK, [(0x558b4,), (0x5cb88, 1)], loop=True)
        self.cpu.pc = 0x11d24

    # -- running ----------------------------------------------------------
    def save_png(self, path, scale=3, swap=True, rotate180=True):
        open(path, 'wb').write(self.png_bytes(scale, swap, rotate180))

    def png_bytes(self, scale=1, swap=True, rotate180=True):
        import zlib, struct
        rows = []
        for y in range(LCD_H):
            line = bytearray()
            for x in range(LCD_W):
                sx, sy = (LCD_W - 1 - x, LCD_H - 1 - y) if rotate180 else (x, y)   # the panel is mounted/scanned upside down
                o = (sy * LCD_W + sx) * 2
                v = (self.fb[o] << 8 | self.fb[o + 1]) if swap else (self.fb[o + 1] << 8 | self.fb[o])
                r, g, b = (v >> 11) & 31, (v >> 5) & 63, v & 31
                px = bytes(((r << 3) | (r >> 2), (g << 2) | (g >> 4), (b << 3) | (b >> 2))) * scale
                line += px
            rows += [b'\x00' + bytes(line)] * scale
        raw = b''.join(rows)
        def chunk(t, d):
            c = struct.pack('>I', len(d)) + t + d
            return c + struct.pack('>I', zlib.crc32(t + d) & 0xffffffff)
        png = b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', LCD_W * scale, LCD_H * scale, 8, 2, 0, 0, 0)) \
              + chunk(b'IDAT', zlib.compress(raw)) + chunk(b'IEND', b'')
        return png

    def fire_tick(self):
        self.ticks += 1
        for k in [k for k, d in self.pending_release.items() if self.ticks >= d]:
            del self.pending_release[k]
            self.keys.discard(k)
        if self.ticks % self.scan_div == 0:
            self._step_encoders()
        self.next_tick = self.cpu.instructions + TICK_INSTR
        ctrl = self.regs.get(TIMER1, 0)
        if (ctrl & 1) and (ctrl & 0x1000):
            self.cpu.raise_irq(0)

    def run(self, budget):
        """Run with virtual time. Stops on a fault, on the budget, or when the pc stays in a tiny window
        while polling MMIO (a busy-wait on a peripheral flag we do not model)."""
        c = self.cpu
        start = c.instructions
        while c.instructions - start < budget:
            before = self.mmio_reads
            st = c.run(max(1, self.next_tick - c.instructions))
            if st == 6:                              # standby: idle until the next interrupt
                c.status = 0
                self.fire_tick()
                continue
            if st != 0:
                return st
            if c.instructions >= self.next_tick:
                self.fire_tick()
                # polling detector: tiny pc window + many MMIO reads over several ticks
                self.pc_samples.append(c.pc if self.mmio_reads - before > 100 else 1 << 40)
                self.pc_samples = self.pc_samples[-8:]
                if len(self.pc_samples) == 8 and min(self.pc_samples) < (1 << 40) and max(self.pc_samples) - min(self.pc_samples) < 0x80:
                    self.stuck = True
                    return 0
        return 0

    def where(self):
        c = self.cpu
        return f'pc={c.pc:#x} lp={c.r[30]:#x} sp={c.r[31]:#x} instr={c.instructions}'


def setattr_r0(cpu, v):
    cpu.r[0] = v


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--budget', type=int, default=2_000_000)
    ap.add_argument('--start', type=lambda s: int(s, 0), default=0x11d24)
    ap.add_argument('--auto', action='store_true', help='when stuck, answer all-ones on the last polled register and go on (logged)')
    ap.add_argument('--quiet', action='store_true')
    ap.add_argument('--gui', action='store_true', help='replace MainApp (BT-heavy) by a mini bootstrap that starts the GUI + input tasks')
    ap.add_argument('--png', help='write the final LCD frame to this PNG file')
    args = ap.parse_args()
    m = Machine(quiet=args.quiet)
    m.cpu.pc = args.start
    if args.gui:
        m.boot_gui()
    st = m.run(args.budget)
    auto = []
    while args.auto and m.stuck and len(auto) < 60:
        cands = [x for x in reversed(m.last_reads) if x not in NO_AUTO]
        a = cands[0] if cands else None
        if a is None or m.reg_values.get(a) == 0xFFFFFFFF:
            break
        m.reg_values[a] = 0xFFFFFFFF
        auto.append((a, m.cpu.pc))
        m.stuck = False
        st = m.run(args.budget)
    if auto:
        print('auto-ready (addr, pc):', [(hex(a), hex(p)) for a, p in auto])
    print(f'result: {"STUCK in polling loop" if m.stuck else STATUS.get(st, st)}  {m.where()}')
    if m.stuck:
        print('last MMIO reads:', [hex(a) for a in m.last_reads])
    if st in (2, 3, 5):
        print('error:', m.cpu.error)
    print('hooks called:', m.hooks_called)
    if args.png:
        m.save_png(args.png)


if __name__ == '__main__':
    main()
