/* URX Core75 Web Driver
 * Standalone WebHID configurator that speaks the QMK/VIA raw-HID protocol.
 *
 * Raw HID: usage page 0xFF60, usage 0x61, 32-byte reports, report id 0.
 * VID 0x36B0, wired PID 0x3130, 2.4 GHz PID 0x3002.
 */

'use strict';

// ---------------------------------------------------------------- protocol
const REPORT_LEN = 32;

const CMD = {
  GET_PROTOCOL:        0x01,
  GET_KB_VALUE:        0x02,
  SET_KB_VALUE:        0x03,
  CUSTOM_SET:          0x07,
  CUSTOM_GET:          0x08,
  CUSTOM_SAVE:         0x09,
  EEPROM_RESET:        0x0A,
  BOOTLOADER:          0x0B,
};

const CH = { CUSTOM: 0, BACKLIGHT: 1, RGBLIGHT: 2, RGB_MATRIX: 3, AUDIO: 4, LED_MATRIX: 5 };

// id_qmk_rgb_matrix_value
const RMV = { BRIGHTNESS: 1, EFFECT: 2, SPEED: 3, COLOR: 4 };

// keyboard custom channel (CH.CUSTOM) value ids, from the firmware
const CUSTOM_V = {
  PER_KEY_COLOR:    1,
  PER_KEY_BRIGHT:   2,
  PALETTE:          3,
  SLEEP_TIMER:      4,
  SAVE:             5,
  SOCD:             6,
  BATTERY:          7,
  WIRELESS_BRIGHT:  8,
};

const PER_KEY_MODE = 255;

// ---------------------------------------------------------------- effect catalog
// ids verified against the compiled firmware enum.
const EFFECT_GROUPS = [
  {
    label: 'Basic',
    effects: [
      { id: 0,   name: 'None', color: false },
      { id: 1,   name: 'Solid Colour', color: true },
      { id: 255, name: 'Per Key RGB', color: false, note: 'Per-key colours are set from VIA / URX HUB, not this page.' },
    ],
  },
  {
    label: 'URX Custom',
    effects: [
      { id: 53, name: 'Aurora',        color: true },
      { id: 54, name: 'Plasma',        color: true },
      { id: 55, name: 'Ocean',         color: false, note: 'Fixed teal/blue palette.' },
      { id: 56, name: 'Lava',          color: false, note: 'Fixed warm ember palette.' },
      { id: 57, name: 'Comet',         color: true },
      { id: 58, name: 'Scanner',       color: true },
      { id: 59, name: 'Neon Pulse',    color: true },
      { id: 60, name: 'Spectrum',      color: true },
      { id: 61, name: 'Rainbow Sweep', color: false, note: 'Full-spectrum rainbow.' },
      { id: 62, name: 'Twinkle',       color: true },
      { id: 63, name: 'Cyberpunk',     color: false, note: 'Fixed magenta/cyan.' },
      { id: 64, name: 'Vortex Spin',   color: true },
      { id: 65, name: 'Key Ripple',    color: true, note: 'Reactive: lights keys as you type.' },
      { id: 66, name: 'Meteor Shower', color: true },
      { id: 67, name: 'Dual Breathe',  color: true },
    ],
  },
  {
    label: 'PaletteFX',
    palette: true,
    effects: [
      { id: 47, name: 'Gradient', color: false, palette: true },
      { id: 48, name: 'Flow',     color: false, palette: true },
      { id: 49, name: 'Ripple',   color: false, palette: true },
      { id: 50, name: 'Sparkle',  color: false, palette: true },
      { id: 51, name: 'Vortex',   color: false, palette: true },
      { id: 52, name: 'Reactive', color: false, palette: true },
    ],
  },
  {
    label: 'Stock',
    effects: [
      { id: 2,  name: 'Alphas Mods', color: false },
      { id: 3,  name: 'Vertical Gradient', color: true },
      { id: 4,  name: 'Horizontal Gradient', color: true },
      { id: 5,  name: 'Breathing', color: true },
      { id: 6,  name: 'Band Sat', color: true },
      { id: 7,  name: 'Band Val', color: true },
      { id: 8,  name: 'Band Pinwheel Sat', color: true },
      { id: 9,  name: 'Band Pinwheel Val', color: true },
      { id: 10, name: 'Band Spiral Sat', color: true },
      { id: 11, name: 'Band Spiral Val', color: true },
      { id: 12, name: 'Cycle All', color: false },
      { id: 13, name: 'Cycle Left Right', color: false },
      { id: 14, name: 'Cycle Up Down', color: false },
      { id: 15, name: 'Rainbow Moving Chevron', color: false },
      { id: 16, name: 'Cycle Out in', color: false },
      { id: 17, name: 'Cycle Out in Dual', color: false },
      { id: 18, name: 'Cycle Pinwheel', color: false },
      { id: 19, name: 'Cycle Spiral', color: false },
      { id: 20, name: 'Dual Beacon', color: true },
      { id: 21, name: 'Rainbow Beacon', color: false },
      { id: 22, name: 'Rainbow Pinwheels', color: false },
      { id: 23, name: 'Flower Blooming', color: false },
      { id: 24, name: 'Raindrops', color: false },
      { id: 25, name: 'Jellybean Raindrops', color: false },
      { id: 26, name: 'Hue Breathing', color: false },
      { id: 27, name: 'Hue Pendulum', color: true },
      { id: 28, name: 'Hue Wave', color: true },
      { id: 29, name: 'Pixel Flow', color: true },
      { id: 30, name: 'Digital Rain', color: true },
      { id: 31, name: 'Solid Reacting', color: true },
      { id: 32, name: 'Solid Reactive Wide', color: true },
      { id: 33, name: 'Solid Reactive Multiwide', color: true },
      { id: 34, name: 'Solid Reactive Cross', color: true },
      { id: 35, name: 'Solid Reactive Multicross', color: true },
      { id: 36, name: 'Solid Reactive Nexus', color: true },
      { id: 37, name: 'Solid Reactive Multinexus', color: true },
      { id: 38, name: 'Splash', color: true },
      { id: 39, name: 'Multisplash', color: true },
      { id: 40, name: 'Solid Splash', color: true },
      { id: 41, name: 'Solid Multisplash', color: true },
      { id: 42, name: 'Starlight', color: true },
      { id: 43, name: 'Starlight Dual Sat', color: true },
      { id: 44, name: 'Starlight Dual Hue', color: true },
      { id: 45, name: 'Riverflow', color: true },
    ],
  },
];

const PALETTES = [
  'Afterburn', 'Amber', 'Bad Wolf', 'Carnival', 'Classic', 'Dracula', 'Groovy',
  'Not Pink', 'Phosphor', 'Polarized', 'Rose Gold', 'Sport', 'Synthwave',
  'Thermal', 'Viridis', 'Watermelon',
];

const SWATCHES = [
  '#ff3dab', '#ffffff', '#ff0000', '#ff8000', '#ffe600',
  '#37e2c9', '#00a2ff', '#7d3cff',
];

// flatten for lookup
const EFFECT_INDEX = {};
for (const g of EFFECT_GROUPS) for (const e of g.effects) EFFECT_INDEX[e.id] = Object.assign({ group: g.label }, e);

// ---------------------------------------------------------------- state
let device = null;
let pending = null;
let chain = Promise.resolve();
let suppressUI = false;

const $ = (id) => document.getElementById(id);

// ---------------------------------------------------------------- hud helpers
function toast(msg, ms = 2200) {
  const t = $('toast');
  t.textContent = msg;
  t.classList.remove('hidden');
  clearTimeout(toast._t);
  toast._t = setTimeout(() => t.classList.add('hidden'), ms);
}

function setConnected(on, name = '') {
  $('status-dot').classList.toggle('on', on);
  $('status-text').textContent = on ? (name || 'Connected') : 'Disconnected';
  $('connect-btn').textContent = on ? 'Disconnect' : 'Connect';
  $('main').classList.toggle('hidden', !on);
}

// ---------------------------------------------------------------- VIA transport
function toReport(bytes) {
  const buf = new Uint8Array(REPORT_LEN);
  for (let i = 0; i < bytes.length && i < REPORT_LEN; i++) buf[i] = bytes[i] & 0xff;
  return buf;
}

function onInputReport(e) {
  if (!pending) return;
  const data = new Uint8Array(e.data.buffer, e.data.byteOffset, e.data.byteLength);
  const resolve = pending;
  pending = null;
  resolve(data);
}

function sendReceive(bytes, timeout = 800) {
  return new Promise((resolve, reject) => {
    if (!device) return reject(new Error('Not connected'));
    let settled = false;
    pending = (data) => { settled = true; resolve(data); };
    device.sendReport(0, toReport(bytes)).catch((err) => {
      if (!settled) { pending = null; reject(err); }
    });
    setTimeout(() => {
      if (!settled) { pending = null; reject(new Error('Device did not respond')); }
    }, timeout);
  });
}

// Serialise all requests so replies can't cross.
function tx(bytes) {
  const p = chain.then(() => sendReceive(bytes), () => sendReceive(bytes));
  chain = p.catch(() => {});
  return p;
}

// convenience wrappers
const setBrightness = (v)      => tx([CMD.CUSTOM_SET, CH.RGB_MATRIX, RMV.BRIGHTNESS, v]);
const setEffect     = (v)      => tx([CMD.CUSTOM_SET, CH.RGB_MATRIX, RMV.EFFECT, v & 0xff]);
const setSpeed      = (v)      => tx([CMD.CUSTOM_SET, CH.RGB_MATRIX, RMV.SPEED, v]);
const setColor      = (h, s)   => tx([CMD.CUSTOM_SET, CH.RGB_MATRIX, RMV.COLOR, h, s]);
const setPalette    = (i)      => tx([CMD.CUSTOM_SET, CH.CUSTOM, CUSTOM_V.PALETTE, i]);
const saveKb        = ()       => Promise.all([tx([CMD.CUSTOM_SAVE, CH.RGB_MATRIX]), tx([CMD.CUSTOM_SAVE, CH.CUSTOM])]);

const getBrightness = async () => (await tx([CMD.CUSTOM_GET, CH.RGB_MATRIX, RMV.BRIGHTNESS]))[3];
const getEffect     = async () => (await tx([CMD.CUSTOM_GET, CH.RGB_MATRIX, RMV.EFFECT]))[3];
const getSpeed      = async () => (await tx([CMD.CUSTOM_GET, CH.RGB_MATRIX, RMV.SPEED]))[3];
const getColor      = async () => { const r = await tx([CMD.CUSTOM_GET, CH.RGB_MATRIX, RMV.COLOR]); return [r[3], r[4]]; };
const getPalette    = async () => (await tx([CMD.CUSTOM_GET, CH.CUSTOM, CUSTOM_V.PALETTE]))[3];
const getBattery    = async () => (await tx([CMD.CUSTOM_GET, CH.CUSTOM, CUSTOM_V.BATTERY]))[3];

// ---------------------------------------------------------------- color helpers
function hexToHsv255(hex) {
  const r = parseInt(hex.slice(1, 3), 16) / 255;
  const g = parseInt(hex.slice(3, 5), 16) / 255;
  const b = parseInt(hex.slice(5, 7), 16) / 255;
  const max = Math.max(r, g, b), min = Math.min(r, g, b), d = max - min;
  let h = 0;
  if (d !== 0) {
    if (max === r) h = ((g - b) / d) % 6;
    else if (max === g) h = (b - r) / d + 2;
    else h = (r - g) / d + 4;
    h /= 6;
    if (h < 0) h += 1;
  }
  const s = max === 0 ? 0 : d / max;
  return [Math.round(h * 255), Math.round(s * 255)];
}

// ---------------------------------------------------------------- UI
function buildEffectSelect() {
  const sel = $('effect');
  sel.innerHTML = '';
  for (const g of EFFECT_GROUPS) {
    const og = document.createElement('optgroup');
    og.label = g.label;
    for (const e of g.effects) {
      const o = document.createElement('option');
      o.value = String(e.id);
      o.textContent = e.name;
      og.appendChild(o);
    }
    sel.appendChild(og);
  }
}

function buildPaletteSelect() {
  const sel = $('palette');
  sel.innerHTML = '';
  PALETTES.forEach((p, i) => {
    const o = document.createElement('option');
    o.value = String(i);
    o.textContent = p;
    sel.appendChild(o);
  });
}

function buildSwatches() {
  const wrap = $('swatches');
  wrap.innerHTML = '';
  for (const c of SWATCHES) {
    const s = document.createElement('div');
    s.className = 'swatch';
    s.style.background = c;
    s.title = c;
    s.addEventListener('click', () => { $('color').value = c; applyColor(); });
    wrap.appendChild(s);
  }
}

function refreshEffectUI() {
  const id = Number($('effect').value);
  const meta = EFFECT_INDEX[id] || {};
  $('effect-note').textContent = meta.note || '';
  $('info-effect').textContent = id === PER_KEY_MODE ? '255 (Per Key)' : String(id);

  const showPalette = !!meta.palette;
  const showColor = meta.color === true && id !== 0 && id !== PER_KEY_MODE;
  $('palette-wrap').classList.toggle('hidden', !showPalette);
  $('color-wrap').classList.toggle('hidden', !showColor);
}

async function applyColor() {
  if (suppressUI) return;
  const [h, s] = hexToHsv255($('color').value);
  try { await setColor(h, s); } catch (e) { toast(e.message); }
}

// ---------------------------------------------------------------- connect
const FILTERS = [
  { vendorId: 0x36b0, productId: 0x3130, usagePage: 0xff60, usage: 0x61 },
  { vendorId: 0x36b0, productId: 0x3002, usagePage: 0xff60, usage: 0x61 },
  { vendorId: 0x36b0, usagePage: 0xff60, usage: 0x61 },
];

async function connect() {
  if (!('hid' in navigator)) {
    toast('WebHID not supported. Use Chrome or Edge over https/localhost.');
    return;
  }
  try {
    const [dev] = await navigator.hid.requestDevice({ filters: FILTERS });
    if (!dev) return;
    await dev.open();
    device = dev;
    device.addEventListener('inputreport', onInputReport);
    setConnected(true, dev.productName || 'Connected');
    await loadState();
  } catch (e) {
    toast('Connect failed: ' + e.message);
  }
}

function disconnect() {
  if (device) {
    device.removeEventListener('inputreport', onInputReport);
    device.close().catch(() => {});
  }
  device = null;
  pending = null;
  setConnected(false);
}

async function loadState() {
  suppressUI = true;
  try {
    const [bright, effect, speed, color, palette, battery] = await Promise.all([
      getBrightness().catch(() => 200),
      getEffect().catch(() => 1),
      getSpeed().catch(() => 128),
      getColor().catch(() => [0, 255]),
      getPalette().catch(() => 0),
      getBattery().catch(() => null),
    ]);

    $('info-product').textContent = (device && device.productName) || 'URX Core75';

    const on = effect !== 0;
    $('power').checked = on;

    // pick nearest known effect id
    const known = EFFECT_INDEX[effect] ? effect : 1;
    $('effect').value = String(known);

    $('brightness').value = bright; $('bright-val').textContent = bright;
    $('speed').value = speed;       $('speed-val').textContent = speed;

    // HSV -> hex for the color input
    $('color').value = hsv255ToHex(color[0], color[1], 255);

    $('palette').value = String(palette);
    $('info-battery').textContent = battery == null ? '—' : battery + '%';
    $('info-mode').textContent = 'Wired / 2.4G';

    refreshEffectUI();
  } finally {
    suppressUI = false;
  }
}

function hsv255ToHex(h, s, v) {
  const hh = (h / 255) * 6, ss = s / 255, vv = v / 255;
  const c = vv * ss, x = c * (1 - Math.abs((hh % 2) - 1)), m = vv - c;
  let r = 0, g = 0, b = 0;
  if (hh < 1) [r, g, b] = [c, x, 0];
  else if (hh < 2) [r, g, b] = [x, c, 0];
  else if (hh < 3) [r, g, b] = [0, c, x];
  else if (hh < 4) [r, g, b] = [0, x, c];
  else if (hh < 5) [r, g, b] = [x, 0, c];
  else [r, g, b] = [c, 0, x];
  const to = (n) => Math.round((n + m) * 255).toString(16).padStart(2, '0');
  return '#' + to(r) + to(g) + to(b);
}

// ---------------------------------------------------------------- events
function wire() {
  buildEffectSelect();
  buildPaletteSelect();
  buildSwatches();
  refreshEffectUI();

  $('connect-btn').addEventListener('click', () => (device ? disconnect() : connect()));

  $('power').addEventListener('change', async (e) => {
    if (suppressUI) return;
    try { await setEffect(e.target.checked ? Number($('effect').value) : 0); await saveKb(); }
    catch (err) { toast(err.message); }
  });

  $('effect').addEventListener('change', async (e) => {
    refreshEffectUI();
    if (suppressUI) return;
    try {
      await setEffect(Number(e.target.value));
      $('power').checked = true;
    } catch (err) { toast(err.message); }
  });

  $('speed').addEventListener('input', (e) => {
    $('speed-val').textContent = e.target.value;
    if (suppressUI) return;
    clearTimeout(wire._speedT);
    wire._speedT = setTimeout(() => setSpeed(Number(e.target.value)).catch(() => {}), 80);
  });

  $('brightness').addEventListener('input', (e) => {
    $('bright-val').textContent = e.target.value;
    if (suppressUI) return;
    clearTimeout(wire._brightT);
    wire._brightT = setTimeout(() => setBrightness(Number(e.target.value)).catch(() => {}), 80);
  });

  $('color').addEventListener('input', () => { clearTimeout(wire._colorT); wire._colorT = setTimeout(applyColor, 60); });

  $('palette').addEventListener('change', async (e) => {
    if (suppressUI) return;
    try { await setPalette(Number(e.target.value)); } catch (err) { toast(err.message); }
  });

  $('save-btn').addEventListener('click', async () => {
    try { await saveKb(); toast('Saved to keyboard'); } catch (e) { toast(e.message); }
  });

  $('reset-btn').addEventListener('click', async () => {
    try {
      await setEffect(1);
      await setBrightness(200);
      await setSpeed(128);
      await setColor(...hexToHsv255('#ff3dab'));
      await setPalette(0);
      await saveKb();
      await loadState();
      toast('Lighting reset to defaults');
    } catch (e) { toast(e.message); }
  });

  navigator.hid?.addEventListener('disconnect', (e) => {
    if (device && e.device === device) disconnect();
  });
}

document.addEventListener('DOMContentLoaded', wire);
