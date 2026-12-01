# Using the control page

Open `http://lumina.local/` (or the sender's IP) on any phone or PC on the same Wi-Fi.
- **Several phones can be open at once.** Changes show up on the others within a few seconds.
- **Everything saves by itself** about 3 s after the last change.

The page has three tabs.

## Live

The tab for running a night.

- **Brightness.**
- **Eight looks.** Pick which ones in Setup → Live page.
- **Colour mood** (see below).
- **Strobe:**
  - the big **STROBE** button;
  - strobe colour, strobe brightness and sensitivity.
- **EQ** (bass / mid / high), shown only on the split looks.

## Advanced

- **Source:**

  | Source | What drives the lights |
  |---|---|
  | **Auto** | SoundSwitch while it sends light. When it stops or goes dark: Hybrid for about 10 s, then Audio |
  | **SoundSwitch** | Art-Net only. If it stops, the last frame holds |
  | **Hybrid** | Your look, in the colour mood; the music drives the motion and kicks |
  | **Audio** | The look reacts to the line input |
  | **Standalone** | The look runs at a steady level, no audio needed |

- **Look:** every look, by genre.
  - **Club:** Hyper Strobe, Hyper Scatter / Grid / Mirror, DnB Split, Split Mirror / Blocks / Strobe, Laser Sweep, DnB Split Original.
  - **General:** Strobe, Drop Strobe, Solid, Space Pulse, Twinkle, Spectrum.
  - **Chill:** Aurora Drift, Starfield, Neon Scanner.
  - **Halloween:** Candle Flicker, Witch's Brew, Ghost Drift, Pumpkin Patch, Blood Drip, Graveyard Fog.
  - **Retired genres:** House, Techno, Drum & Bass, Acid and Meters are hidden by default; Setup → Advanced page buttons shows them.
- **Colour and Colour mood.**
- **Feel sliders:** speed, density, audio response, decay, sparkle.
  - Remembered per look.
  - **Reset look** goes back to the look's starting values.
- **SoundSwitch looks** (Auto and SoundSwitch sources only):
  - a **beam** that follows Pan/Tilt;
  - a **kick look**: Ripple, Glitter, Shatter, Comet, Pump, Duck, Ping-Pong;
  - **UV sparkle**;
  - **FX Strobe**;
  - **spaced cells**, which leave a dark gap between SoundSwitch cells.
- **Strobe settings** (max flashes per second) and the **Status light** switch.

Panels the current source doesn't use are hidden.

## Setup

| Section | What it does |
|---|---|
| Power & safety | Brightness cap (all sources); **Flashing looks**, the global kill switch for every flash |
| Live page | Which looks and moods appear on Live |
| SoundSwitch fixture | Layout L1–L6, cells, Split cells across strands, Beam strength and reach ([soundswitch.md](soundswitch.md)) |
| Advanced page buttons | Hide looks you don't use |
| Strands | Active strands; per-strand on/off, pin, LED count, LED type |
| Colour calibration | Channel order, per-channel scale, gamma, test colours |
| Audio input | Audio profiles, meters, tuning |
| Receiver updates | Puts a room on Wi-Fi for 10 minutes for a wireless update |
| Diagnostics | Loop and HTTP timing, memory, Art-Net, rooms |
| Reset | Load default audio tuning and looks. Wiring and colour calibration are kept |

## Colour moods

- **A mood folds every look's colours into one range**, such as Red–Orange, Cyan–Blue, Purple or Pink. It covers the looks, Hybrid and SoundSwitch cells.
- **Cycle** (no mood picked) steps through all the moods: 15 s each, with a 5 s fade. The rooms change together because they follow the sender's clock.
- **Some looks keep their own colours:**
  - white (saturation 0) stays white;
  - the Halloween looks and DnB Split Original keep their colours.

## Strobe and safety

- **Strobe is off at every boot.** The **STROBE** button turns on the full-strip flash on each kick, in the strobe colour and brightness.
- **Off means no whole-strip flashes**, from any look or source. Flash looks keep only their small flashes.
- **Sensitivity:** below **Always**, strobe flashes only in the loud parts and from the drop.
- **Max flashes per second** caps every flash on the rig. The default is 3, the hard limit 15.
- **Setup → Power & safety → Flashing looks off** stops every flash, whatever else is set.

## Audio input and profiles

**Audio profiles** are at the top of Setup → Audio input: one button per input, for example "DJ controller" and "AVR pre-out".
- **The lit button** is the profile in use. Changes to the tuning below go to it.
- **Tapping the other button** loads its tuning; the meters re-learn the levels.
- **Rename** renames the lit button (up to 20 characters).
- **Not part of a profile:** the looks, colours and send interval.

**Meters:** volume, bass, mid, high, left and right, each 0–255. The raw text line under them shows the input levels before scaling.

| Control | What it does |
|---|---|
| **Floors** (volume, bass, mid, high) | Anything below the floor reads 0. Set them in silence, just above the noise |
| **Gains** | Scale each band. The meters also adapt to the loudest recent music, so gain mostly sets how far above the floor music lands |
| **Attack / Release / Peak decay** | How fast the meters rise, fall, and forget a loud peak |
| **Input shift** | Bit shift from the 32-bit ADC sample to 16 bits. Leave it at 16 unless the input clips or is very quiet |
| **Send every (ms)** | Packet interval to the receivers (33 ms is about 30/s) |
| **Re-learn levels** | Forget the learned peaks, e.g. after changing the source volume |
| **Load clean baseline** | The default tuning, as a starting point |

**A clean, strong input matters more than tuning.** If the noise in silence is close to quiet music, use a hotter or fixed-level output ([hardware.md](hardware.md#audio-input-level)).

## Touch panel view

`http://<sender>/?view=live` shows only the Live controls. It's meant for a wall-mounted touchscreen in kiosk mode.
- **Two layouts:**
  - the normal Live page, which you can restyle with your browser's own CSS;
  - a five-column layout built into the page (Strobe | looks | moods | brightness + EQ | meters + rooms).
- **Switching layouts:** tap the bottom-right corner three times.
