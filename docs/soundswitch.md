# SoundSwitch (Art-Net)

Lumina's sender is an **Art-Net node**: SoundSwitch can run the lights from a scripted show. Tested with SoundSwitch 2.11 and Serato DJ Pro on macOS. The steps below may differ a little in other versions.

## How it connects

- **Same network:** SoundSwitch and the sender must be on the **same subnet**. Discovery (ArtPoll) is broadcast and doesn't cross VLANs.
- **Discovery:** SoundSwitch polls about once a second. The sender answers as **"Lumina S3"** and advertises its own IP.
- **Unicast:** SoundSwitch then sends DMX straight to that address, on UDP port 6454, universe 0 ("Universe One").
- **Paused or stopped shows** keep sending their last frame, so Lumina stays on SoundSwitch. **Auto** falls back to Hybrid and then Audio only when SoundSwitch stops sending or goes dark.
- **Tracks with no script** give a frozen look. Use **Hybrid** for those, e.g. streaming tracks in Serato that SoundSwitch can't script.

## 1. Turn on Art-Net output

1. **Open Preferences:** in SoundSwitch's Edit Mode, click **Preferences** (top right), then the **Hardware** tab.
2. **Enable Art-Net** and choose the network adapter the computer uses for that subnet.
3. **Assign the node:** when **Lumina S3** appears, assign it to **Universe One**.

## 2. Make the fixture profiles (Fixture Manager)

Lumina reads SoundSwitch's channels according to the **layout** picked in Setup → SoundSwitch fixture. Make two profiles:

**`Lumina Strip`**, with two modes:

| Mode | Channels | Map |
|---|---|---|
| `5 Cell Dim` | 16 | Intensity (in Cell 1) = 1; Cell 1 R/G/B = 2/3/4 … Cell 5 = 14/15/16 |
| `5 Cell Dim Strobe` | 17 | As above, plus Strobe (in Cell 5) = 17 |

**`Lumina FX`**: one cell named `Main`, set up as a moving head, with 5 channels: **Intensity, Strobe, Pan, Tilt, UV**.

Notes:
- **Don't add a `MASTER` cell.** Check Fixture rejects an empty one, so put the dimmer and strobe in the first and last cells.
- **Run Fixtures → Check Fixture**, then **File → Save Workspace**.

## 3. Make a venue per layout (Edit Mode → DMX Map, Universe 1)

| Venue / Lumina layout | Patch | Start addresses | Lumina FX at | Cells |
|---|---|---|---|---|
| **L1 6x5 Dim + FX** | 6 × `5 Cell Dim` | 1, 17, 33, 49, 65, 81 | 97 | 30 |
| **L2 12x5 Dim + FX** | 12 × `5 Cell Dim` | 1, 17 … 177 (every 16) | 193 | 60 |
| **L3 18x5 Dim + FX** | 18 × `5 Cell Dim` | 1, 17 … 273 (every 16) | 289 | 90 |
| **L4 6x5 Dim Strobe + FX** | 6 × `5 Cell Dim Strobe` | 1, 18 … 86 (every 17) | 103 | 30 |
| **L5 12x5 Dim Strobe + FX** | 12 × `5 Cell Dim Strobe` | 1, 18 … 188 (every 17) | 205 | 60 |
| **L6 18x5 Dim Strobe + FX** | 18 × `5 Cell Dim Strobe` | 1, 18 … 290 (every 17) | 307 | 90 |

- **Patch in strip order:** the first address is the strand's data-input end.
- **No yellow (cross-patched) warnings:** the DMX icon should stay normal.
- **L1 is a good start.**

## 4. Use it

1. **Pick the layout:** Setup → SoundSwitch fixture → **Layout**, the same as the venue. The page shows the build plan.
2. **Select the venue** in SoundSwitch and re-run **AutoScript** on your tracks.
3. **Set the source** to **Auto** or **SoundSwitch** (Advanced → Source).

What Lumina does with the channels:
- **Cells:** SoundSwitch's colours and chases, blended between neighbouring cells, and folded into the colour mood if one is set.
- **Dimmer:** Cell 1's intensity.
- **Strobe** (L4–L6): flashes a fixture's last cell, only while Strobe is on, and never faster than the max rate.
- **Lumina FX:**
  - a beam that follows Pan/Tilt;
  - a kick look on kicks;
  - a UV sparkle;
  - FX Strobe across all cells.

  All of them are set under Advanced → SoundSwitch looks.
- **Kicks:** timed by Lumina's own kick detector when music reaches the line input; without audio, the FX Intensity pulses stand in.
- **Split cells across strands** (Setup): strand 1 shows the first half of the fixtures and strand 2 the second.

## Check it without SoundSwitch

From a PC on the same network:

```sh
python tools/testbench/artnet_send.py --to <sender IP> --seconds 10
curl http://<sender IP>/api/artnet
```

`/api/artnet` should show frames arriving on universe 0.
