# Hardware

**Don't change the proven pin maps during the PlatformIO port or the refactor.** Date every measurement you add.

## Sender: ESP32-S3 + PCM1808

| PCM1808 signal | ESP32-S3 GPIO (since 2026-11-18) | Before |
|---|---|---|
| SCKI / MCLK | 38 | 20 |
| BCK | 39 | 21 |
| LRCK | 40 | 47 |
| DOUT | 41 | 48 |

- **Replacement S3 (2026-11-18):** the first S3 was fried (cause unknown). The spare is the same model, and the PCM1808 moved to GPIO 38–41, the same wire order seven pins further along the same header. This frees GPIO48 (the onboard RGB LED) and GPIO19/20 (native USB). It avoids the strapping pins (0, 3, 45, 46), the octal PSRAM (35–37) and the UART (43, 44). The first PCM1808 on the new board read all zeros (DOUT held low, clocks good at the S3 pins); a replacement module worked (2026-11-21).
- **Levels on the new board (2026-11-21, `/api/live` raw RMS, shift 16):**
  - FLX4 line out, decks stopped: volume about 12 typical, 37 peak.
  - FLX4 playing a track: about 715 typical, 2,400 loudest, no clipping.
  - PC bench chain (Modi/Magni): noise about 20 with bursts to about 110, from the PC end (unplugged input: 5.5 / 24; a shorter cable made no difference). A -12 dBFS tone read about 3,100, full scale about 12,400, no clipping.
  - Saved volume floor 60 (default 44; tuned for the FLX4). Bass, mid and treble floors unchanged.

- A common ground is required.
- MD0, MD1, and FMT are tied to ground.
- The PCM1808 needs MCLK, which is why the S3 handles audio (the classic ESP32 was awkward).
- The audio source is the DDJ-FLX4's RCA line out.
- The S3 is powered and programmed over USB.
- **Bench audio source (2026-10-12):** PC → Schiit Modi 3E (USB DAC) → Schiit Magni (amp) → the Magni's output → PCM1808 input. There are no speakers in the chain. The Magni is an amplifier, so its output can exceed the PCM1808's line-level input range. Keep its volume at a fixed position.
  - **Measured 2026-10-12, Magni knob about at the middle, Windows volume unchanged.** Phase 7 meter (`src/sender/main.cpp`), dBFS of the ADC's true 32-bit full scale:
    - a tone sweep at -12 dBFS digital (25%) read **-24.8 dBFS peak** and -28 dBFS RMS on both channels, at 100 Hz, 1 kHz, and 6 kHz alike;
    - 0 clips;
    - silence read -55 dBFS peak and -67 dBFS RMS.
  - So a full-scale 0 dBFS track would peak around -13 dBFS at the ADC: about 13 dB of headroom and no clipping. This holds only if the knob and the Windows volume stay where they are.
- **Unknown:** the exact S3 dev board model (CH343 USB serial, a big RGB LED, a red power LED and a green activity LED).
- **Onboard RGB LED:** since the 2026-11-18 pin move, GPIO48 is free and the firmware reports the Status light switch usable (owner to confirm the switch). History, from the old wiring (tested 2026-10-31): it is on **GPIO48**, which was the PCM1808 DOUT line. Writes to GPIO38 never reached it, and it changes colour by itself because the audio data line drives it. The owner saw it white, then red. Lumina can't switch it off while DOUT is on GPIO48. **Options (wiring is the owner's):**
  - **Move PCM1808 OUT from GPIO48 to GPIO38** (free, on the same header). Claude then changes `PIN_DIN` to 38, the Advanced → Status light switch controls the LED, and the audio levels need one re-check.
  - Or open the board's RGB solder jumper, if it has one (on the back, near the LED).
  - Or cover the LED.

## Receiver: ESP32-WROOM + Four Strands

| Strand | GPIO |
|---|---|
| 1 | 33 |
| 2 | 25 |
| 3 | 26 |
| 4 | 27 |

- Soldered and tested on a proto board. Data path: GPIO → level converter → 330 Ω → strip DIN.
- **2026-10-12 incident:** 12 V touched wires at the level converter. Afterwards:
  - The WROOM boots and logs normally.
  - GPIO 33/25/26/27 all drive high and low correctly. Their internal pull-downs read 1, which fits the pull-up resistors on a BSS138-style converter's channels (UNVERIFIED, depends on the converter type).
  - Strand 1 (first 10 LEDs, level 24/255) showed red, green, blue, and white correctly (owner-observed).
  - The converter channels for strands 2–4 haven't been tested with a strip yet.
- This is the **physical** order. The sender defaults and the receiver output must both match it.
- **Color order is RGB**, not GRB. Data rate is 800 kHz.

## Strips and Power

- The strips are 12 V addressable. WS2815 has been confirmed working. I've also mentioned having "the 11s," probably 12 V WS2811-type strips; still to be confirmed.
- They run from a separate 12 V LED supply. **That supply's ground must be tied to the ESP32 ground**, or the data signal has no reference.
- **Owner, 2026-10-14:**
  - 12 V supply rated **90 W (7.5 A)**; plan for about 80% continuous, about 6 A.
  - Level converter is a 3.3 V → 5 V type (rail measurements and part number still to come).
  - Strands 2–4 are being mounted; likely the **same effect on all four strands**.
- **Strips ordered (owner, 2026-10-15):** 30 m of WS2815 12 V, as 6 rolls of 5 m. Each roll has 30 LEDs/m (150 LEDs, which matches one 150-LED strand), is rated **9 W/m**, and is IP30 (bare, uncoated).
- **Brightness budget (from the seller's rating; confirm with one measured current):**
  - 9 W/m ÷ 30 LEDs/m = 0.3 W per LED, which is 25 mA per LED at 12 V. This replaces the earlier 15 mA guess.
  - One roll (one strand) at full white: 45 W, about 3.75 A.
  - Four strands: 180 W, about 15 A, against the supply's roughly 6 A continuous budget. Full white on all four needs a cap of about 40% (about 100/255).
  - The `rgbScale` of 128/255/126 already halves red and blue, so the firmware's full white is about 10 A. That is still above the budget.
  - All six rolls lit at full white would be 270 W; that would need a bigger supply.
- **Brightness cap (2026-10-16):** one saved cap now applies to every source (Setup → Power & safety, `/api/control?cap=`). The owner removed the 25% limit, so it defaults to 100% (no cap). One strand at full white (about 3.75 A) is within the supply; all four (about 15 A) are not. Before strands 2–4 are connected: fuses and injection, plus a bigger supply or a cap of about 40%.
- **Wiring proposal (owner decides):**
  - A 5 A fuse on each strand's 12 V feed, since one strand draws at most about 3.75 A.
  - Feed 12 V at the input end of each roll. Also feed the far end if the last LEDs look dim or shift in colour at full white.
  - On WS2815 strips, tie the first LED's **BI** (backup data) pad to ground.
  - Keep the level converter.
- **Unknown, to inspect:**
  - strip type and LED count per strand;
  - PSU voltage and current rating;
  - fusing;
  - power-injection layout;
  - the level converter's part number. The owner confirmed one is fitted (2026-10-12), type not yet known: a 74AHCT125/74HCT245 buffer, or a BSS138-style bidirectional module;
  - 330 Ω data series resistors are fitted (owner, 2026-10-12);
  - bulk capacitors at the strips.
- **Recommendations for a permanent or product build:**
  - common ground;
  - a series resistor on each data line;
  - a level shifter;
  - power injection sized to the LED count;
  - a fuse per feed;
  - bulk capacitance at each strip.

## RF

- Keep the ESP32 antennas clear of proto boards, wiring, and enclosures.
- A blocked antenna once caused 3–347 ms ping swings and 0.24–0.46 s API calls. Unblocking it fixed the problem. Updated numbers haven't been recorded.

## Self-Check Test Bench (Phase 7)

| Check | How | Verifies |
|---|---|---|
| Boot, version, heap, errors | Structured serial lines from both boards on their COM ports | Firmware runs, no resets or panics |
| Self-test | Serial `selftest` command and an S3 diagnostics endpoint (JSON) | Config CRC, Wi-Fi, ESP-NOW, PCM1808 state |
| ESP-NOW | Capture both boards at once; match sequence numbers sent and received | Delivery and loss rate |
| Audio | PC line out → PCM1808 input (3.5 mm-to-RCA cable) playing known tones, e.g. 60 Hz, 1 kHz, 8 kHz, silence, left only, right only | Bass, mid, treble, left/right, noise floor |
| LEDs | USB webcam aimed at the strips; `pattern` command (e.g. strand 1 red, 2 green, 3 blue, 4 white, then chases); Claude inspects captured frames | Strand order, RGB vs GRB, white not red, all strands alive |
| Persistence | Change a setting over HTTP, reset the board over serial, read it back | The save/load config blob |

- **Webcam:** lock exposure and white balance if possible, run the strips at low brightness, and judge order and hue rather than exact color.
- **Audio:** the PC's line out replaces the FLX4 only during tests. Watch for hum from a ground loop.
- **What still needs me:** whether effects look good, heat and power, physical wiring, and SoundSwitch.

## Boards (to confirm in Phase 7)

The serial ports go in `CLAUDE.local.md`.

### S3 sender (read with esptool `flash_id`, 2026-10-12)

- Chip: ESP32-S3 (QFN56), revision v0.2, 40 MHz crystal.
- Flash: 16 MB, quad (4 data lines), 3.3 V.
- PSRAM: 8 MB embedded (AP_3v3).
- USB-serial: WCH CH343 (VID:PID `1A86:55D3`). Windows already has its driver.
- Onboard RGB: GPIO48, per the v20.1 boot log and confirmed by test on 2026-10-31 (see above): it shares the PCM1808 DOUT line.
- Firmware on the board: the boot banner says `Lumina v20.1`, but the committed v22 sender prints that same stale banner (`lumina_sender_v2.ino` line 3507), so the board is probably running v22. `AudioLedPacket` size is 107, and the dual-slot CRC config loads slot `cfgA`.
- Module: **ESP32-S3-WROOM-1 N16R8** (owner read the shield label, 2026-10-12). Espressif's ESP32-S3-WROOM-1 datasheet ordering table lists the N16R8 as 16 MB quad flash with 8 MB **octal** PSRAM. PlatformIO therefore needs `qio_opi` memory (flash QIO, PSRAM OPI). With octal PSRAM, GPIO35–37 are used internally and aren't free.
- **UNVERIFIED:** the dev board carrying the module. The PlatformIO board ID gets chosen in the S3 test project.

### WROOM receiver (read with esptool `flash_id`, 2026-10-12)

- Chip: ESP32-D0WD-V3 (revision v3.1), dual core, 240 MHz, 40 MHz crystal.
- Flash: 4 MB. No PSRAM reported.
- USB-serial: Silicon Labs CP210x (VID:PID `10C4:EA60`). Windows already has its driver.
- **UNVERIFIED:** the dev board model. A D0WD-V3 with 4 MB flash and a CP210x matches the common ESP32-DevKitC / ESP32-WROOM-32E boards (PlatformIO `esp32dev`). Check the module label.
- Firmware on the board: `Lumina LED Receiver V22`, which matches the committed `lumina_receiver_v2.ino`. It expects a 107-byte packet. It scans channels 1–11, then locks to the sender (it locked on channel 6).
- Saved config: 4 strands, pins 33/25/26/27, 150 LEDs each, `WS2815/WS2812 RGB 800k`, `rgbScale=[128,255,126]`.
- Baseline (15 s capture with the S3 sending): `fps=41` and `show=23566us`. Writing 4 × 150 LEDs one strand after another takes about 23.6 ms, which caps the frame rate near 42 fps. Receive loss was 8 out of 290 (about 3%), with `bad=0`.

## Two-Room Rig (Phase 15, 2026-10-27)

| Room | Receiver build | Strand | Data pin | LEDs |
|---|---|---|---|---|
| 1 | `receiver` | 1 (strand 2 optional, GPIO 25) | GPIO 33 | about 450 |
| 2 | `receiver_room2` | 3 (strand 4 optional, GPIO 27) | GPIO 26 | about 450 |

- **Short data runs.** A long data wire caused random single-pixel flicker on 2026-10-25; the fix was a short run. That's why each area gets its own receiver next to its strip.
- **Each room has its own 12 V supply.** Tie its ground to that room's receiver GND near the strip's input.
- **At the strip input:** a 330 Ω resistor in series with the data line, and WS2815 **BI tied to GND** at the first LED.
- **Power (measured by the owner, 2026-10-28):** each room's supply draws **3.7 A max at full white** (450 LEDs), well under the 9 W/m rating's 11 A estimate and inside one 90 W supply's about 6 A continuous budget. One supply per room, no brightness cap. If a room grows past 450 LEDs, measure again; add a second supply with injection or set Setup → Power & safety → Brightness cap if it nears 6 A.
- **Fusing (proposal; wiring is the owner's):** a 5 A fuse on each 12 V feed, at the supply.
- **USB:** the WROOMs' COM numbers follow the USB socket. Each board's log says `room=1` or `room=2`.
- **Updates over Wi-Fi (Phase 16):** with the Phase 16 firmware, receivers update with `tools/ota_update.py --room N`; they stay mounted. USB is only for recovery (a bad image, or firmware older than Phase 16). Each room's status (online, frame rate, loss, signal) is on the controller page.

