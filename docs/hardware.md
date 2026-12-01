# Hardware

Wiring and power are your responsibility. Double-check against your own boards' pinouts before powering anything.

## Sender: ESP32-S3 + PCM1808

| PCM1808 pin | ESP32-S3 GPIO |
|---|---|
| SCKI / MCLK | 38 |
| BCK | 39 |
| LRCK / LRC | 40 |
| OUT / DOUT | 41 |
| GND | GND |
| VCC / 3.3 V / 5 V | per your module's markings |

- **MD0, MD1 and FMT go to GND.** That selects I2S slave mode at 24-bit.
- **The PCM1808 needs a master clock (MCLK).** The S3 generates it, which is why the S3 handles audio.
- **Pins to avoid if you move these:**
  - the strapping pins, 0, 3, 45 and 46;
  - 35–37 (used by octal PSRAM on N16R8 boards);
  - 43 and 44 (the UART);
  - 19 and 20 (native USB).

  The pins are set in `src/sender/audio/PCM1808.h`.
- **Power and flash the S3 over its UART USB socket** (the CH343/CP210x one).
- **Status light:** the onboard RGB LED (GPIO48 on most S3 dev boards) can show the Wi-Fi state. Turn it on with Advanced → Status light.

### Audio input level

The PCM1808 wants a **line-level** signal on its RCA jacks.

| Source | How it does |
|---|---|
| DJ controller line / booth out | Ideal. A Pioneer DDJ-FLX4 read about 12 (raw RMS) in silence and about 700 typical with music, peaking near 2,400 with no clipping |
| AVR **main pre-out** | Works, but its level follows the volume knob. At normal listening levels it was about a tenth of the DJ controller, and the noise sat close to quiet music |
| AVR **Zone 2 pre-out set to "Fixed"**, or a **Rec/Tape out** | Best AVR option: full line level whatever the volume |
| AVR subwoofer pre-out | Avoid: bass only |
| Headphone amp | Fine at a fixed, moderate volume; an amp can overdrive the input |

The raw readings above are the `raw*` values in `/api/live` (input shift 16). Tune each input once and save it as an **audio profile** ([using.md](using.md#audio-input-and-profiles)).

## Receivers: ESP32 + LED strands

Each receiver drives two strand outputs:

| Output | GPIO | Room 1 (`receiver`) | Room 2 (`receiver_room2`) |
|---|---|---|---|
| 1 | 33 | strand 1 | strand 3 |
| 2 | 25 | strand 2 | strand 4 |

- **Both rooms are wired the same way.** The room 2 build maps the sender's strands 3–4 onto its own outputs 1–2.
- **Setup → Strands** sets each strand's pin, LED count and type. The defaults are pins 33/25/26/27, RGB order at 800 kHz.
- **One room is enough.** A single receiver can run strands 1–2 on its own.

### Data line, per strand

```text
ESP32 GPIO ──► level shifter (3.3 V → 5 V) ──► 330 Ω ──► strip DIN
ESP32 GND  ─────────────────────────────────────────────► strip GND (and the 12 V supply's GND)
```

- **Use a level shifter.** A 74AHCT125 or 74HCT245 buffer is best; BSS138 modules work for short runs.
- **Keep the data wire short.** A long data run caused random single-pixel flicker; put each receiver next to its strip.
- **On WS2815 strips, tie the first LED's BI (backup data) pad to GND.**
- **Colour order is RGB on the tested WS2815.** If red and green swap, change the LED type or Setup → Colour calibration → Channel order.

## Power

- **Each room gets its own 12 V supply.** Tie its ground to that room's receiver GND, near the strip input.
- **Fuse every 12 V feed at the supply.** A 5 A fuse suits about 450 LEDs.
- **Budget:**
  - The strip rating (9 W/m at 30 LEDs/m) works out to 25 mA per LED at full white, which is a worst case.
  - Measured: 450 WS2815 LEDs drew **3.7 A** at full white.
  - Plan on about 80% of the supply's rating as continuous: a 90 W (7.5 A) supply gives about 6 A.
- **Brightness cap:** if a room nears its budget, set Setup → Power & safety → Brightness cap. It applies to every source.
- **Long runs:** feed 12 V at the strip input, and also at the far end if the last LEDs dim or shift colour at full white.
- **Bulk capacitor:** put a 1000 µF capacitor across 12 V and GND at each strip input.

## Radio (ESP-NOW and Wi-Fi)

- **Keep the antennas clear.** Keep both boards' antenna ends away from metal, proto boards, wiring and the LED supply. A blocked antenna once caused large ping swings and slow page loads.
- **Check each room's signal.** The page shows it (RSSI) and its packet loss.
  - Around −65 dBm is comfortable.
  - Below about −78 dBm, loss climbs.
  - A crowd weakens 2.4 GHz further.
- **Place the sender where it can reach both rooms.** If one room is weak, move it toward that room or higher up.
- **The receivers follow the sender's Wi-Fi channel automatically.** Nothing to set.
