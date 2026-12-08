# URX Core75 — Web Driver

A standalone, dependency-free web configurator for the URX Core75. It talks to
the keyboard directly over **WebHID** using the QMK/VIA raw-HID protocol — no
installation, no VIA download, no drivers.

## What it does

- Switch between all built-in effects, PaletteFX effects, **and the new URX
  Core75 custom effects**.
- Global brightness and effect speed.
- Primary colour (HSV) for effects that use it.
- PaletteFX palette selection.
- Battery readout.
- Save settings to the keyboard's EEPROM.

It does not do keymap editing (use VIA / Vial / URX HUB for that).

## Requirements

- **Chrome or Edge** (WebHID). Firefox and Safari are not supported.
- A **secure context**: `https://` or `http://localhost`. Opening the file
  directly with `file://` will not work.
- Connect the keyboard over **USB** or the **2.4 GHz dongle**.

## Running it

### Option A — local server (recommended)

From this folder:

```bash
python -m http.server 5173
```

Then open <http://localhost:5173>.

### Option B — host it

Upload this folder to any static host (GitHub Pages, Netlify, Cloudflare Pages,
etc.) and open the URL. Browsers only allow WebHID on `https`/`localhost`.

## Using it

1. Plug in the keyboard (USB or 2.4 GHz).
2. Click **Connect** and pick *URX Core75* in the browser popup.
3. Pick an effect, tweak brightness / speed / colour.
4. Click **Save to keyboard** to persist your choice.

> Only one app can talk to the keyboard's raw-HID interface at a time. Close
> VIA / URX HUB before connecting here.

## How it works

| Item | Value |
| --- | --- |
| Vendor ID | `0x36B0` |
| Wired Product ID | `0x3130` |
| 2.4 GHz Product ID | `0x3002` |
| Raw HID usage page | `0xFF60` |
| Raw HID usage | `0x61` |
| Report length | 32 bytes, report id 0 |

Commands follow the VIA protocol:

- `0x07` custom set value → `[0x07, channel, value_id, ...data]`
- `0x08` custom get value
- `0x09` custom save
- RGB Matrix channel = `3`; brightness/effect/speed/colour = `1/2/3/4`

## Effect IDs (must match the firmware)

```
Basic:      0 None, 1 Solid, 255 Per Key RGB
URX Custom: 53..67  Aurora, Plasma, Ocean, Lava, Comet, Scanner, Neon Pulse,
                    Spectrum, Rainbow Sweep, Twinkle, Cyberpunk, Vortex Spin,
                    Key Ripple, Meteor Shower, Dual Breathe
PaletteFX:  47..52  Gradient, Flow, Ripple, Sparkle, Vortex, Reactive
Stock:      2..45
```
