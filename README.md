# Lumina

**Turn cheap LED strips into a light show that actually follows the music.**

Lumina is a DIY lighting rig for house parties and small venues, built from a few ESP32 boards. Plug in the audio from your DJ controller or AV receiver and the lights hit on the kicks, breathe through the breakdowns and go off on the drop. If you DJ with SoundSwitch, it can run your scripted light show instead.

I built it to light up a two-room party space, and that's still what it runs.

## Why Lumina

- **It really listens.** A proper audio ADC (the PCM1808) feeds the music into an ESP32-S3, which splits it into bass, mids and highs and picks out the kicks as they happen. You don't need a microphone or a laptop.
- **It speaks SoundSwitch.** Lumina shows up in SoundSwitch as an Art-Net node, so AutoScript can drive your strips like real stage fixtures. When SoundSwitch stops sending, Auto mode goes back to following the music on its own.
- **Control it from any phone.** The sender serves its own web page on your Wi-Fi, so there's no app to install and no account or cloud. It also has a full-screen layout for a wall-mounted touchscreen.
- **One controller, two rooms.** One sender runs a receiver in each room over ESP-NOW, which goes board to board, not through your router. Each receiver draws the effects itself, so long strips stay smooth. The page shows each room's frame rate, signal and dropped packets.
- **About 50 looks** across Club, General, Chill and Halloween, plus kick looks and colour moods that keep both rooms in step. Leave the mood on Cycle and it drifts through the colours by itself.
- **A strobe you can trust.**
  - It's off every time the system starts.
  - It never flashes faster than the limit you set (3 per second by default, 15 at most).
  - You can set it to fire only in the loud parts.
  - One switch turns off every flashing look.

  Flashing light can trigger seizures in people with photosensitive epilepsy, so tell your crowd when it's on.
- **Set it and forget it.** Settings save themselves a few seconds after you change them. Receivers update over Wi-Fi, so they can stay mounted. Each audio input (say, your DJ controller and your AV receiver) keeps its own tuning, one tap away.

## How it fits together

```text
 DJ controller / AVR ──RCA──► PCM1808 ──I2S──► ESP32-S3 sender ──ESP-NOW──► Room 1 receiver ──► strands 1–2
                                                  ▲     │                 └► Room 2 receiver ──► strands 3–4
 SoundSwitch (Mac/PC) ──Art-Net (Wi-Fi)───────────┘     └── control page on your phone (Wi-Fi)
```

The sender doesn't stream pixels. About 30 times a second it sends a small packet with the look, the colours, the audio levels and the kicks, and each receiver draws the effect for its own strips. That keeps the radio link light, even with hundreds of LEDs per room.

## What you need

| Part | Notes |
|---|---|
| ESP32-S3 dev board (the sender) | Tested with an ESP32-S3-WROOM-1 N16R8 (16 MB flash, 8 MB PSRAM) |
| PCM1808 ADC module | Line-level stereo input on RCA |
| One ESP32 dev board per room (the receivers) | Tested with an ESP32-WROOM-32 (`esp32dev`) |
| 12 V addressable LED strip | Tested with WS2815, 30 LEDs/m, about 450 LEDs per room. WS2812, WS2811 and SK6812 work too |
| A 12 V supply per room | Tested with 90 W; 450 LEDs drew 3.7 A at full white |
| A 3.3 V → 5 V level shifter, 330 Ω resistors and fuses | One shifter channel and resistor per data line, one fuse per 12 V feed. See [docs/hardware.md](docs/hardware.md) |

## Getting started

1. Wire it up using [docs/hardware.md](docs/hardware.md).
2. Install [PlatformIO](https://platformio.org/install), in VS Code or on the command line.
3. Copy `include/secrets.example.h` to `include/secrets.h` and add your Wi-Fi details. Git ignores that file, so your password stays out of the repo.
4. Flash the boards:
   ```sh
   pio run -e sender -t upload --upload-port <sender port>
   pio run -e receiver -t upload --upload-port <room 1 port>
   pio run -e receiver_room2 -t upload --upload-port <room 2 port>   # only if you have a second room
   ```
5. Open `http://lumina.local/` on your phone. If that doesn't load, use the sender's IP address, which it prints to its serial log at 115200 baud. Set up your strips under **Setup → Strands**, then pick a look.

The full walkthrough is in [docs/setup.md](docs/setup.md).

## Docs

| Doc | What's in it |
|---|---|
| [hardware.md](docs/hardware.md) | Pins, wiring, power, fusing, audio input levels, antenna tips |
| [setup.md](docs/setup.md) | Building, flashing, first boot, wireless receiver updates |
| [using.md](docs/using.md) | The control page: sources, looks, moods, strobe, audio tuning |
| [soundswitch.md](docs/soundswitch.md) | Running Lumina from SoundSwitch over Art-Net |
| [api.md](docs/api.md) | The HTTP API, for scripts and home automation |
| [how-it-works.md](docs/how-it-works.md) | Architecture, the radio packet, storage, code layout |
| [tools.md](docs/tools.md) | PC tools: wireless updates, page builder, test bench |
| [troubleshooting.md](docs/troubleshooting.md) | When something doesn't work |

## What's next

Things I'm planning to add:

- **More ways to reach the receivers:** sending straight to each receiver (unicast) or over UDP on your Wi-Fi, as well as the ESP-NOW broadcast.
- **Relay outputs:** switch a dedicated strobe or other effects on and off from Lumina.
- **Home Assistant:** connect Lumina to Home Assistant so your smart lights can join the show.

Have an idea or found a bug? [Open an issue](https://github.com/bcmumma/esp32-lumina/issues).

## Repo layout

```text
src/sender/     ESP32-S3 firmware: audio, Art-Net, web page and API, ESP-NOW
src/receiver/   ESP32 receiver firmware: effects and LED output
lib/            Shared modules with unit tests (protocol, Art-Net, moods, routing, ...)
test/           On-device unit tests (pio test -e sender_test)
include/        secrets.example.h (copy it to secrets.h)
tools/          Page builder, wireless updater, test bench scripts
docs/           Documentation
```

## History

Lumina started as a pair of Arduino sketches. Version 2.0 is a full rebuild in PlatformIO, with shared, tested libraries. The original sketches are in the [v1.0.0 release](https://github.com/bcmumma/esp32-lumina/releases/tag/v1.0.0), and the last Arduino version is in [commit 45b807d](https://github.com/bcmumma/esp32-lumina/tree/45b807d).

This is a hobby project, shared as-is. Expect to adjust the pins, LED counts and audio tuning for your own build.

## License

MIT. See [LICENSE](LICENSE).
