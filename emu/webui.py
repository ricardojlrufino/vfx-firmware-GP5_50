#!/usr/bin/env python3
"""Web UI for the GP-50 emulator: a Python HTTP server runs the real firmware on the NDS32 core in real time,
streams the LCD (PNG) and LED bits to the browser (server-sent events) and takes pin events back.

  python3 emu/webui.py [--port 8050] [--speed 1.0]      then open http://127.0.0.1:8050/

Endpoints: GET /  (emu/webui/index.html), GET /app.js, GET /stream (SSE), POST /input {t: press|release|turn, name, dir}"""
import sys, json, time, base64, argparse, threading
from pathlib import Path
from http.server import ThreadingHTTPServer, BaseHTTPRequestHandler
HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
from run_app import Machine, TICK_INSTR

WEB = HERE / 'webui'
FILES = {'/': ('index.html', 'text/html; charset=utf-8'), '/index.html': ('index.html', 'text/html; charset=utf-8'),
         '/app.js': ('app.js', 'application/javascript; charset=utf-8')}
KEYS = {'FS1', 'FS2', 'DRUM', 'GLOBAL', 'SAVE', 'EXIT', 'PARA'}
ENCS = {'L', 'M', 'R', 'PARA'}


class Emu(threading.Thread):
    def __init__(self, speed):
        super().__init__(daemon=True)
        self.m = Machine(quiet=True)
        self.m.boot_gui()
        self.speed = speed
        self.lock = threading.Lock()
        self.version = 0
        self.png = b''
        self.error = ''

    def run(self):
        m, last, t_last = self.m, -1, time.time()
        while True:
            now = time.time()
            dt = min(now - t_last, 0.1)
            t_last = now
            with self.lock:
                st = m.run(int(dt * self.speed * 1000 * TICK_INSTR)) if not self.error else 0
                if st:
                    self.error = f'emulation stopped: status {st} {m.cpu.error}'
                if m.flushes != last:
                    last = m.flushes
                    self.png = m.png_bytes(1)
                    self.version += 1
            time.sleep(0.012)

    def apply(self, ev):
        name, kind = ev.get('name'), ev.get('t')
        with self.lock:
            if kind == 'press' and name in KEYS: self.m.press(name)
            elif kind == 'release' and name in KEYS: self.m.release(name)
            elif kind == 'turn' and name in ENCS: self.m.turn(name, 1 if ev.get('dir', 1) > 0 else -1)


class Handler(BaseHTTPRequestHandler):
    emu = None
    def log_message(self, *a): pass

    def do_GET(self):
        if self.path in FILES:
            f, ctype = FILES[self.path]
            body = (WEB / f).read_bytes()
            self.send_response(200); self.send_header('Content-Type', ctype); self.send_header('Content-Length', str(len(body)))
            self.send_header('Cache-Control', 'no-store'); self.end_headers(); self.wfile.write(body)
        elif self.path == '/stream':
            self.send_response(200); self.send_header('Content-Type', 'text/event-stream'); self.send_header('Cache-Control', 'no-store'); self.end_headers()
            seen = -1
            try:
                while True:
                    e = self.emu
                    with e.lock:
                        v, png, bits = e.version, e.png, e.m.leds[0] | e.m.leds[1] << 8
                        t, err = e.m.ticks / 1000, e.error
                    msg = {'leds': bits, 't': t, 'error': err}
                    if v != seen:
                        seen = v; msg['png'] = base64.b64encode(png).decode()
                    self.wfile.write(b'data: ' + json.dumps(msg).encode() + b'\n\n'); self.wfile.flush()
                    time.sleep(0.03)
            except (BrokenPipeError, ConnectionResetError):
                pass
        else:
            self.send_error(404)

    def do_POST(self):
        if self.path == '/input':
            n = int(self.headers.get('Content-Length', 0))
            try: self.emu.apply(json.loads(self.rfile.read(n)))
            except Exception: pass
            self.send_response(204); self.end_headers()
        else:
            self.send_error(404)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--port', type=int, default=8050)
    ap.add_argument('--host', default='127.0.0.1')
    ap.add_argument('--speed', type=float, default=1.0, help='virtual time / wall time')
    a = ap.parse_args()
    Handler.emu = emu = Emu(a.speed)
    emu.start()
    srv = ThreadingHTTPServer((a.host, a.port), Handler)
    print(f'GP-50 emulator on http://{a.host}:{a.port}/')
    try: srv.serve_forever()
    except KeyboardInterrupt: pass


if __name__ == '__main__':
    main()
