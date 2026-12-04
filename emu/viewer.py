#!/usr/bin/env python3
"""Live window for the GP-50 emulator: 160x128 LCD (panel is mounted upside down, rotated back here),
PC keyboard / mouse wheel mapped to the pedal controls, and the LED shift-register bits.

  python3 emu/viewer.py [--scale 4] [--speed 1.0]

Keys: Q/A = L knob (Master) +/-    W/S = M knob (BPM) +/-    E/D = R knob (P-VOL) +/-
      Up/Down or mouse wheel = PARA knob (preset)    Enter = PARA push
      1 = FS1   2 = FS2   3 = DRUM   4 = GLOBAL   5 = SAVE   Esc = EXIT"""
import sys, time, argparse
from array import array
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import tkinter as tk
from run_app import Machine, LCD_W, LCD_H, TICK_INSTR

HOLD = {'1': 'FS1', '2': 'FS2', '3': 'DRUM', '4': 'GLOBAL', '5': 'SAVE', 'Escape': 'EXIT', 'Return': 'PARA'}
TURN = {'q': ('L', 1), 'a': ('L', -1), 'w': ('M', 1), 's': ('M', -1), 'e': ('R', 1), 'd': ('R', -1),
        'Up': ('PARA', 1), 'Down': ('PARA', -1)}
LUT = [bytes(((v >> 11 << 3) | (v >> 13), ((v >> 5) & 63) << 2 | ((v >> 5) & 63) >> 4, (v & 31) << 3 | (v & 31) >> 2)) for v in range(65536)]


class Viewer:
    def __init__(self, scale, speed):
        self.m = m = Machine(quiet=True)
        m.boot_gui()
        self.scale, self.speed = scale, speed
        self.root = root = tk.Tk()
        root.title('GP-50 emulator')
        self.img = tk.PhotoImage(width=LCD_W, height=LCD_H)
        self.canvas = tk.Canvas(root, width=LCD_W * scale, height=LCD_H * scale + 40, bg='#111', highlightthickness=0)
        self.canvas.pack()
        self.shown = self.canvas.create_image(0, 0, anchor='nw')
        self.leds = [self.canvas.create_oval(8 + i * 18, LCD_H * scale + 14, 20 + i * 18, LCD_H * scale + 26, fill='#333', outline='#555')
                     for i in range(16)]
        self.status = self.canvas.create_text(LCD_W * scale - 6, LCD_H * scale + 32, anchor='e', fill='#888', text='')
        self.down = {}
        self.last_flushes = -1
        self.t_last = time.time()
        root.bind('<KeyPress>', self.on_press)
        root.bind('<KeyRelease>', self.on_release)
        root.bind('<MouseWheel>', lambda e: m.turn('PARA', 1 if e.delta > 0 else -1))
        root.bind('<Button-4>', lambda e: m.turn('PARA', 1))
        root.bind('<Button-5>', lambda e: m.turn('PARA', -1))
        root.after(10, self.frame)

    def on_press(self, e):
        k = e.keysym
        if k in HOLD:
            self.down[k] = None                 # cancels a pending auto-repeat release
            self.m.press(HOLD[k])
        elif k.lower() in TURN and k not in self.down:
            self.down[k] = True
            self.m.turn(*TURN[k.lower()])
        elif k.lower() in TURN:
            self.down[k] = True
            self.m.turn(*TURN[k.lower()])

    def on_release(self, e):
        k = e.keysym
        if k in HOLD:
            self.down[k] = 'rel'
            self.root.after(40, lambda: self.finish_release(k))

    def finish_release(self, k):
        if self.down.get(k) == 'rel':           # no new press arrived: real release (not X11 auto-repeat)
            del self.down[k]
            self.m.release(HOLD[k])

    def draw(self):
        a = array('H', bytes(self.m.fb))
        a.byteswap()                            # LVGL buffer is big-endian RGB565
        a.reverse()                             # panel is rotated 180 degrees
        ppm = b'P6 %d %d 255\n' % (LCD_W, LCD_H) + b''.join(LUT[v] for v in a)
        self.img = tk.PhotoImage(data=ppm).zoom(self.scale)
        self.canvas.itemconfig(self.shown, image=self.img)

    def frame(self):
        m = self.m
        t0 = time.time()
        dt = min(t0 - self.t_last, 0.1)         # virtual time follows wall time (capped)
        self.t_last = t0
        st = m.run(int(dt * self.speed * 1000 * TICK_INSTR))
        if st not in (0,):
            self.canvas.itemconfig(self.status, text=f'stopped: status {st} {m.cpu.error}', fill='#e55')
        else:
            if m.flushes != self.last_flushes:
                self.last_flushes = m.flushes
                self.draw()
            bits = m.leds[0] | m.leds[1] << 8
            for i, o in enumerate(self.leds):
                self.canvas.itemconfig(o, fill='#3c3' if bits >> i & 1 else '#333')
            self.canvas.itemconfig(self.status, text=f'{m.ticks / 1000:.1f}s')
            self.root.after(max(1, 16 - int((time.time() - t0) * 1000)), self.frame)
            return
        # emulation stopped: keep the window

    def run(self):
        self.root.mainloop()


if __name__ == '__main__':
    ap = argparse.ArgumentParser()
    ap.add_argument('--scale', type=int, default=4)
    ap.add_argument('--speed', type=float, default=1.0, help='virtual time / wall time')
    a = ap.parse_args()
    Viewer(a.scale, a.speed).run()
