# HTTP API

The sender serves a small JSON API on port 80.
- **Requests:** all endpoints are `GET`; parameters go in the query string.
- **Replies:** each endpoint returns its current state, so calling one with no parameters just reads it.
- **Saving:** changes save by themselves within about 3 s unless noted. There's no authentication: keep the sender on a trusted network.

## Status

| Endpoint | Returns |
|---|---|
| `/health` | Uptime, IP, Wi-Fi signal and channel, free memory, packets per second |
| `/api/state` | Everything: `led` (strand settings), `cfg` (audio tuning), the last packet's levels |
| `/api/live` | Fast-changing audio (`volume`, `bass`, `mid`, `treble`, `left`, `right`, 0–255; `rawVolume` etc. before scaling; `clip`; `beatPulse`), ESP-NOW counters, Wi-Fi, memory and loop/HTTP timing |
| `/api/artnet[?n=channels&reset=1]` | Art-Net diagnostics: frames, universe, rate, first `n` channel values |
| `/api/fixtures` | The SoundSwitch layouts (ids 1–6) and their channel plans |

## Control: `/api/control`

Reads or changes the source, strobe and safety settings. The reply also has `active` (the source in use, and why) and `rooms` (each room's online state, fps, loss, RSSI).

| Parameter | Values | Notes |
|---|---|---|
| `source` | `auto`, `artnet`, `hybrid`, `audio`, `standalone` | Saved |
| `fallback` | `audio`, `standalone` | What Auto falls back to |
| `standalone` | 0–255 | Steady level for Standalone |
| `strobe` | 0, 1 | Full-strip strobe on kicks. **Live only: off at every boot** |
| `strobeHz` | 1–15 | Max flashes per second for every flash |
| `strobeSense` | 0–255 | 255 = always; lower = only in loud parts |
| `strobeLevel` | 0–255 | Brightness of strobe-type flashes |
| `flashLooks` | 0, 1 | Global flash kill switch (0 = no flashing at all) |
| `cap` | 8–255 | Brightness cap for every source (255 = none) |
| `eqBass`, `eqMid`, `eqHigh` | 0–255 | Split looks' band gain (128 = flat) |
| `fixture` | 1–6 or `lumina16` | SoundSwitch layout |
| `address` | 1–497 | DMX start address |
| `cells` | 0–150 | Plain RGB cell count (0 = LUMINA-16) |
| `split` | 0, 1 | Split SoundSwitch cells across strands |
| `cellGap` | 0–12 | Dark gap between cells, in 16ths of a cell |
| `fx`, `fxBeam`, `fxSparkle`, `fxStrobe`, `fxAlways` | 0, 1 | Lumina FX looks |
| `fxHit` | 0–7 | Kick look: off, ripple, glitter, pump, shatter, comet, duck, ping-pong |
| `beam` | 0–255 | Beam strength |
| `spread` | 1–8 | Beam reach |
| `statusLed` | 0, 1 | The sender's onboard RGB status light |
| `update` | 1, 2 | Put that room's receiver into Wi-Fi update mode for 10 minutes (not saved) |

Example: `/api/control?source=hybrid&strobeHz=3`

## Looks and strands: `/api/setLed`

| Parameter | Values |
|---|---|
| `globalBrightness`, `globalHue` | 0–255 |
| `activeStrands` | 1–4 |
| `maxLedsPerStrand` | 1–1000 |
| `colorMap` | 0–5 (RGB, RBG, GRB, GBR, BRG, BGR) |
| `redScale`, `greenScale`, `blueScale` | 0–255 |
| `gamma10` | 10–30 (gamma × 10) |
| `s<N>_enabled` | 0, 1 (N = strand 0–3) |
| `s<N>_pin`, `s<N>_ledCount`, `s<N>_ledType` | Wiring |
| `s<N>_mode` | Look id (see `MODES` in `src/sender/web/index.html`) |
| `s<N>_brightness`, `_hue`, `_saturation`, `_speed`, `_density`, `_sensitivity`, `_strobe`, `_twinkle` | 0–255 (saturation 0 = white) |
| `s<N>_direction` | 0 forward, 1 reverse, 2 mirror |
| `s<N>_strobeColor` | 0 = white, else hue + 1 |
| `s<N>_moodFrom`, `s<N>_moodTo` | Colour mood hue range; equal = no mood, so the cycle runs |

Example: `/api/setLed?s0_mode=25&s1_mode=25`

## Audio tuning

| Endpoint | What it does |
|---|---|
| `/api/setTuning?...` | Any of: `volumeGain`, `bassGain`, `midGain`, `trebleGain`, `lrGain`, `volumeFloor`, `bassFloor`, `midFloor`, `trebleFloor`, `attack`, `release`, `peakDecay`, `shiftTo16`, `packetIntervalMs`, and the `beat*` settings. Changes go to the audio profile in use |
| `/api/audio` | Audio profiles: `{"active":0,"names":["DJ controller","AVR pre-out"]}` |
| `/api/audio?use=N` | Load profile N's tuning (0 or 1) |
| `/api/audio?rename=N&name=TEXT` | Rename profile N (1–20 characters) |
| `/api/resetAgc` | Re-learn the level peaks |
| `/api/resetBeat` | Reset the beat detector |

## Page preferences

| Endpoint | What it does |
|---|---|
| `/api/ui[?liveModes=a,b,...&liveMoods=mask&hideModes=mask&hideKicks=mask&archive=0\|1]` | Live page looks and moods, hidden buttons, retired genres (saved at once) |
| `/api/feel[?mode=N&v=speed,density,response,decay,sparkle]` / `?forget=N\|all` | Remembered Feel sliders per look |

## Saving and defaults

| Endpoint | What it does |
|---|---|
| `/api/save` | Save now (autosave normally does this) |
| `/api/defaults` | Default audio tuning and looks; keeps wiring and colour calibration |
