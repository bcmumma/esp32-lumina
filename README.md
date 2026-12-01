# Lumina

Music-reactive LED lighting for parties and small venues, built on two kinds of ESP32.

- An **ESP32-S3 "sender"** listens to line-level audio through a PCM1808 ADC, can take **Art-Net from SoundSwitch**, and serves a phone-friendly control page on your Wi-Fi.
- One or two **ESP32 "receivers"** (one per room) get the show over **ESP-NOW** and drive up to two addressable LED strands each (WS2815 / WS2812 / WS2811 / SK6812).

The sender doesn't stream pixels. It sends a small packet (look, colours, audio levels, kicks) about 30 times a second, and each receiver draws the effect itself. That keeps the radio link light and long strips smooth.

> **⚠️ Photosensitivity warning.** Lumina can flash and strobe. Flashing at roughly 3–30 flashes per second can trigger seizures in people with photosensitive epilepsy. Strobe is **off at every boot**, every flash is capped at **3 flashes/s by default** (hard limit 15/s), and Setup has a global switch that turns off all flashing. Warn your audience when strobe is in use.

```text
 DJ controller / AVR ──RCA──► PCM1808 ──I2S──► ESP32-S3 sender ──ESP-NOW──► Room 1 receiver ──► strands 1–2
                                                  ▲     │                 └► Room 2 receiver ──► strands 3–4
 SoundSwitch (Mac/PC) ──Art-Net (Wi-Fi)───────────┘     └── control page on your phone (Wi-Fi)
```

## Features

- **About 50 looks** in Club, General, Chill and Halloween groups, plus kick-driven and strobe looks.
- **Five control sources:**
  - **Auto:** SoundSwitch when it plays, otherwise audio.
  - **SoundSwitch:** Art-Net only.
  - **Hybrid:** your look, moved by the music.
  - **Audio:** the look reacts to the line input.
  - **Standalone:** no audio needed.
- **Colour moods:** eight colour ranges, Purple and Pink, or **Cycle**, which steps through all of them. Both rooms stay in step.
- **Strobe controls:** colour, brightness, sensitivity (flash only in loud parts), a max flash rate, and a kill switch.
- **Audio profiles:** one renamable button per audio input, such as a DJ controller and an AVR pre-out. Each keeps its own tuning.
- **Two rooms from one sender:** the page shows each room's status, frame rate, packet loss and signal.
- **Wireless receiver updates:** started from the sender, so the receivers can stay mounted.
- **Autosave:** settings are saved about 3 s after each change, in CRC-checked flash on the sender.
- **On-device unit tests** for the protocol, Art-Net, routing, moods and more.

## What you need

| Part | Notes |
|---|---|
| ESP32-S3 dev board (sender) | Tested: ESP32-S3-WROOM-1 **N16R8** (16 MB flash, 8 MB PSRAM) |
| PCM1808 ADC module | Line-level stereo input on RCA |
| ESP32 dev board per room (receiver) | Tested: ESP32-WROOM-32 (`esp32dev`) |
| 12 V addressable strip(s) | Tested: WS2815, 30 LEDs/m, about 450 LEDs per room |
| 12 V supply per room | Tested: 90 W; measured 3.7 A at full white for 450 LEDs |
| 3.3 V → 5 V level shifter, 330 Ω resistors, fuses | One shifter channel and resistor per data line, one fuse per 12 V feed; see [docs/hardware.md](docs/hardware.md) |

## Quick start

1. **Wire it up:** [docs/hardware.md](docs/hardware.md).
2. **Install** [PlatformIO](https://platformio.org/install), either in VS Code or the CLI.
3. **Add your Wi-Fi:** copy `include/secrets.example.h` to `include/secrets.h` and fill it in. It's gitignored.
4. **Flash the boards:**
   ```sh
   pio run -e sender -t upload --upload-port <sender port>
   pio run -e receiver -t upload --upload-port <room 1 port>
   pio run -e receiver_room2 -t upload --upload-port <room 2 port>   # optional second room
   ```
5. **Open the page:** go to `http://lumina.local/`, or the sender's IP, which it prints on its serial log at 115200 baud. Set your strands under **Setup → Strands**, then pick a look.

The full walkthrough is in [docs/setup.md](docs/setup.md).

## Docs

| Doc | What's in it |
|---|---|
| [docs/hardware.md](docs/hardware.md) | Pins, wiring, power, fusing, audio input levels, antenna tips |
| [docs/setup.md](docs/setup.md) | Build, flash, first boot, wireless receiver updates |
| [docs/using.md](docs/using.md) | The control page: Live, Advanced, Setup; sources, moods, strobe, audio tuning |
| [docs/soundswitch.md](docs/soundswitch.md) | Driving Lumina from SoundSwitch over Art-Net |
| [docs/api.md](docs/api.md) | The HTTP API |
| [docs/how-it-works.md](docs/how-it-works.md) | Architecture, packet, storage, code layout |
| [docs/tools.md](docs/tools.md) | PC tools: wireless updates, page builder, test bench |
| [docs/troubleshooting.md](docs/troubleshooting.md) | When something doesn't work |

## Repo layout

```text
src/sender/     ESP32-S3 firmware: audio, Art-Net, web page and API, ESP-NOW
src/receiver/   ESP32 receiver firmware: effects and LED output
lib/            Shared, unit-tested modules (protocol, Art-Net, moods, routing, ...)
test/           On-device unit tests (pio test -e sender_test)
include/        secrets.example.h (copy to secrets.h)
tools/          Page builder, wireless updater, test bench scripts
docs/           Documentation
```

## Status

This is a hobby project that runs a real two-room setup. It's shared as-is: expect to adjust pins, LED counts and audio tuning for your own build.

Release v2.0 is a PlatformIO rebuild. The original Arduino sketches are in the [v1.0.0 release](https://github.com/bcmumma/esp32-lumina/releases/tag/v1.0.0), and the last Arduino version is in [commit 45b807d](https://github.com/bcmumma/esp32-lumina/tree/45b807d).

## License

MIT; see [LICENSE](LICENSE).
