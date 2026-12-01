# How it works

## The big picture

```text
PCM1808 ─I2S─► ESP32-S3 sender ──ESP-NOW broadcast──► receiver (room 1) ─► strands 1–2
Art-Net ─UDP─►   │  analyse audio                    └► receiver (room 2) ─► strands 3–4
                 │  pick the source (Auto/...)
                 └─ web page + JSON API
```

### Sender (ESP32-S3)

About 30 times a second, the sender:

1. **reads** a block of 48 kHz / 32-bit stereo audio from the PCM1808;
2. **analyses** it: band filters for bass, mid and high, plus volume and left/right. An automatic gain stage scales each level to 0–255 above its floor, and a kick detector marks the bass hits;
3. **picks the source** (Auto, SoundSwitch, Hybrid, Audio or Standalone) and, for SoundSwitch, decodes the Art-Net channels for the selected layout;
4. **broadcasts one packet** over ESP-NOW on its Wi-Fi channel. The packet carries the levels, the kick pulse, the sender's clock, the strobe state and each strand's settings. SoundSwitch cell colours go in separate cell packets.

### Receivers (ESP32)

Each receiver:
- **locks** to the sender's channel (the packet announces it);
- **draws** the look for its two strands, on every frame and on its own CPU;
- **saves nothing:** wiring, calibration and looks arrive in every packet.

Things that must match in both rooms use the sender's clock from the packet: the colour-mood cycle and drifting colours.

## Packet

- `lib/LuminaProtocol/LuminaProtocol.h` is the single definition. It's shared by both builds and guarded by `static_assert`.
- The state packet is **112 bytes, version 13**. Receivers also accept version 12, the first 107 bytes.
- Four strand slots of 18 bytes: mode, brightness, hue, saturation, speed, density, sensitivity, strobe, twinkle, direction, pin, LED type, LED count, strobe colour, mood range.
- `lib/RoomMap` rewrites the packet as each room sees it. Room 2's receiver moves slots 3–4 onto its outputs 1–2.

## Heartbeat and wireless updates

- **Heartbeat:** each receiver broadcasts a heartbeat once a second: room, packets received and lost, frame rate, signal (RSSI), uptime.
- **Room status:** `lib/Heartbeat` on the sender turns those into a room status. A room goes offline after 5 s of silence, and a restart shows as uptime going backwards.
- **Update mode:** `/api/control?update=N` makes the sender tell room N to join your Wi-Fi. It serves an update page at `/update` for 10 minutes while still drawing the show. `tools/ota_update.py` uploads to it.

## Safety in the firmware

- **Strobe is never saved as on.** It's off after every restart.
- **One rig-wide strobe gate per room** limits every flash to the max rate (default 3/s, hard limit 15/s in `LuminaProtocol.h`).
- **Flashing looks off** (the global switch) blocks every flash at that gate.
- **The brightness cap** applies to every source.

## Storage (sender NVS)

| Namespace | What | Notes |
|---|---|---|
| `lumina_cfg` | Audio tuning + LED settings | Two alternating slots with a CRC (`cfgA`/`cfgB`), so a power cut mid-save keeps the previous copy |
| `lumina_ctl` | Source, fallback, strobe rate and sensitivity, SoundSwitch layout, safety switches | Own CRC record |
| `lumina_ui` | Live page picks, hidden buttons, remembered Feel sliders | |
| `lumina_audio` | Audio profiles (tuning + name per input) | |

New features use their own namespaces so the main config blob, and everything already saved, keeps loading.

## Code layout

| Sender (`src/sender/`) | |
|---|---|
| `main.cpp` | Setup order; the audio → analyse → send loop |
| `audio/PCM1808` | Pins and I2S setup |
| `audio/AudioAnalyzer` | Band filters, AGC, kick detection |
| `config/ConfigManager` | Tuning defaults and the dual-slot config store |
| `lighting/LightingState` | Strand settings and defaults |
| `lighting/ControlRouter` | Source choice, SoundSwitch layouts, strobe and safety |
| `network/WiFiManager` | Wi-Fi join and recovery, static IP, mDNS (`lumina.local`), status light |
| `network/ArtNetReceiver` | Art-Net DMX and ArtPoll replies |
| `network/EspNowSender` | Broadcasts, rate limit, statistics; heartbeats in |
| `web/LuminaWebServer` | The JSON API and autosave |
| `web/index.html` | The control page source; `tools/build_page.py` turns it into `IndexHtml.cpp` |

| Receiver (`src/receiver/`) | |
|---|---|
| `main.cpp` | Packet hand-off, loss counting, frame loop |
| `network/EspNowReceiver` | Receive, channel lock |
| `network/UpdateMode` | Wireless update mode |
| `lighting/LedOutput` | NeoPixel strands, colour calibration |
| `lighting/Renderer`, `lighting/Effects` | The looks |

| Shared (`lib/`) | |
|---|---|
| `LuminaProtocol` | Packet definitions |
| `ArtNet`, `Lumina16`, `FixtureLayout`, `CellFrame` | Art-Net parsing and SoundSwitch layouts |
| `SourceRouter` | Auto / Hybrid / fallback rules |
| `Mood` | Colour moods and the cycle |
| `StrobeAuto` | Strobe sensitivity (loud parts only) |
| `HitDetector`, `FxLayer` | Kick detection, Lumina FX looks |
| `RoomMap`, `Heartbeat` | Two-room mapping and room status |

Each library has unit tests in `test/` that run on the S3 (`pio test -e sender_test`).

## Adding a look

1. **Write the effect** in `src/receiver/lighting/Effects.cpp` and dispatch it in `Renderer.cpp`.
2. **Give it a new id.** Never renumber existing ones: saved settings and SoundSwitch use them. Raise `LED_MODE_MAX` if needed.
3. **Add it to `MODES`, and to a genre in `GENRES`,** in `src/sender/web/index.html`. Then run `python tools/build_page.py`.
4. **Build both firmwares and update the receivers.**
