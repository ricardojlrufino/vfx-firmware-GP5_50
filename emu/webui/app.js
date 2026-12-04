// GP-50 web UI: the LCD and LEDs come from the emulator (Python server), input goes back as pin events.
const $ = (id) => document.getElementById(id);
const send = (o) => fetch('/input', { method: 'POST', body: JSON.stringify(o) }).catch(() => {});
const log = (t) => { $('statusLog').textContent = t; };

// --- LCD + LED stream (server-sent events) ---
const ctx = $('lcd').getContext('2d');
let smooth = true;                       // small anti-aliasing: bilinear upscale into a 3x canvas (key P toggles)
let lastImg = null;
function paint() {
  if (!lastImg) return;
  ctx.imageSmoothingEnabled = smooth;
  ctx.imageSmoothingQuality = 'high';
  ctx.drawImage(lastImg, 0, 0, 480, 384);
}
const es = new EventSource('/stream');
es.onmessage = (e) => {
  const m = JSON.parse(e.data);
  if (m.png) {
    const img = new Image();
    img.onload = () => { lastImg = img; paint(); };
    img.src = 'data:image/png;base64,' + m.png;
  }
  window.ledBits = m.leds;
  const bits = m.leds.toString(2).padStart(16, '0');
  log(`t=${m.t.toFixed(1)}s  LED bits ${bits}` + (m.error ? `  ⚠ ${m.error}` : ''));
};
es.onerror = () => log('Connection to the emulator lost');

// --- helpers ---
function holdButton(el, name) {            // real press/release (long-press and combos work like the pedal)
  const down = (e) => { e.preventDefault(); el.classList.add('pressed'); send({ t: 'press', name }); };
  const up = () => { if (el.classList.contains('pressed')) { el.classList.remove('pressed'); send({ t: 'release', name }); } };
  el.addEventListener('pointerdown', down);
  window.addEventListener('pointerup', up);
  el.addEventListener('pointerleave', up);
}
const turn = (name, dir) => send({ t: 'turn', name, dir });

// --- small knobs: L = Master, M = BPM, R = P-VOL ---
const small = { master: ['L', $('knobMaster')], bpm: ['M', $('knobBpm')], pvol: ['R', $('knobPvol')] };
const angle = { L: 0, M: 0, R: 0, PARA: 0 };
function spin(name, el, dir, step) { angle[name] += dir * step; el.style.transform = `rotate(${angle[name]}deg)`; }
document.querySelectorAll('.knob-wrap[data-param]').forEach((wrap) => {
  const [name, el] = small[wrap.dataset.param];
  let y0 = 0, drag = false;
  const adj = (d, n = 1) => { for (let i = 0; i < n; i++) turn(name, d); spin(name, el, d, 6 * n); };
  wrap.addEventListener('mousedown', (e) => { drag = true; y0 = e.clientY; e.preventDefault(); });
  window.addEventListener('mousemove', (e) => {
    if (!drag) return;
    const dy = y0 - e.clientY;
    if (Math.abs(dy) >= 4) { adj(dy > 0 ? 1 : -1); y0 = e.clientY; }
  });
  window.addEventListener('mouseup', () => { drag = false; });
  wrap.addEventListener('wheel', (e) => { e.preventDefault(); adj(e.deltaY < 0 ? 1 : -1, 2); }, { passive: false });
});

// --- PARA: drag/wheel turns, click (without drag) pushes ---
const paraWrap = $('paraKnobWrap'), paraKnob = $('paraKnob');
let paraDrag = false, paraMoved = false, py = 0;
const rotatePara = (d) => { turn('PARA', d); spin('PARA', paraKnob, d, 30); };
paraWrap.addEventListener('mousedown', (e) => { paraDrag = true; paraMoved = false; py = e.clientY; });
window.addEventListener('mousemove', (e) => {
  if (!paraDrag) return;
  const dy = py - e.clientY;
  if (Math.abs(dy) >= 12) { paraMoved = true; rotatePara(dy > 0 ? 1 : -1); py = e.clientY; }
});
window.addEventListener('mouseup', () => {
  if (paraDrag && !paraMoved) { send({ t: 'press', name: 'PARA' }); setTimeout(() => send({ t: 'release', name: 'PARA' }), 120); }
  paraDrag = false;
});
paraWrap.addEventListener('wheel', (e) => { e.preventDefault(); rotatePara(e.deltaY < 0 ? 1 : -1); }, { passive: false });

// --- buttons and footswitches ---
holdButton($('btnSave'), 'SAVE');
holdButton($('btnExitBt'), 'EXIT');
holdButton($('btnGlobal'), 'GLOBAL');
holdButton($('btnDrum'), 'DRUM');
holdButton($('fsA'), 'FS1');
holdButton($('fsB'), 'FS2');
function combo(ms) {
  send({ t: 'press', name: 'FS1' }); send({ t: 'press', name: 'FS2' });
  setTimeout(() => { send({ t: 'release', name: 'FS1' }); send({ t: 'release', name: 'FS2' }); }, ms);
}
$('btnComboTuner').addEventListener('click', () => combo(150));
$('btnComboLooper').addEventListener('click', () => combo(1500));

// --- keyboard ---
const HOLD = { ArrowLeft: 'FS1', ArrowRight: 'FS2', '1': 'FS1', '2': 'FS2', '3': 'DRUM', '4': 'GLOBAL', '5': 'SAVE', Escape: 'EXIT', Enter: 'PARA' };
const TURN = { q: ['L', 1], a: ['L', -1], w: ['M', 1], s: ['M', -1], e: ['R', 1], d: ['R', -1], ArrowUp: ['PARA', 1], ArrowDown: ['PARA', -1] };
const smallEl = { L: $('knobMaster'), M: $('knobBpm'), R: $('knobPvol'), PARA: paraKnob };
window.addEventListener('keydown', (e) => {
  if (e.key === 'p' || e.key === 'P') { smooth = !smooth; paint(); return; }
  if (e.key in HOLD) { e.preventDefault(); if (!e.repeat) send({ t: 'press', name: HOLD[e.key] }); }
  else if (e.key in TURN) { e.preventDefault(); const [n, d] = TURN[e.key]; turn(n, d); spin(n, smallEl[n], d, n === 'PARA' ? 30 : 6); }
});
window.addEventListener('keyup', (e) => { if (e.key in HOLD) send({ t: 'release', name: HOLD[e.key] }); });

// --- the LCD itself acts as the PARA encoder: wheel = turn, click = push ---
const lcdBox = $('lcdScreen');
lcdBox.style.cursor = 'pointer';
lcdBox.title = 'Scroll = PARA knob, click = PARA push';
lcdBox.addEventListener('wheel', (e) => { e.preventDefault(); rotatePara(e.deltaY < 0 ? 1 : -1); }, { passive: false });
lcdBox.addEventListener('pointerdown', (e) => { e.preventDefault(); send({ t: 'press', name: 'PARA' }); });
window.addEventListener('pointerup', () => {});
lcdBox.addEventListener('pointerup', () => send({ t: 'release', name: 'PARA' }));
lcdBox.addEventListener('pointerleave', (e) => { if (e.buttons) send({ t: 'release', name: 'PARA' }); });
