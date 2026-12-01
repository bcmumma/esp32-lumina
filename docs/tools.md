# PC tools

All tools need Python 3. Set up a virtual environment once:

```sh
python -m venv .venv
.venv/bin/pip install -r tools/requirements.txt        # Windows: .venv\Scripts\pip install -r tools\requirements.txt
```

`captures/` and `logs/` are gitignored. Put recordings and frames there: they can contain your LAN addresses or show your room.

## Everyday

| Tool | What it does |
|---|---|
| `tools/ota_update.py --s3 <ip> --room 1\|2 [--no-build]` | Builds a receiver's firmware and updates it over Wi-Fi ([setup.md](setup.md#7-updating-the-receivers-over-wi-fi)) |
| `tools/build_page.py` | Turns `src/sender/web/index.html` into `IndexHtml.cpp`. Run it after editing the page, then rebuild the sender. Never edit `IndexHtml.cpp` by hand |
| `tools/build_page.py --demo out.html` | Writes a stand-alone demo of the page with a simulated API (`tools/page_demo_mock.js`), handy for working on the page without a board |

## Test bench (`tools/testbench/`)

| Tool | What it does |
|---|---|
| `serial_capture.py <secs> <port> [<port>]` | Time-limited serial log from one or more boards (resets them first). Close any serial monitor first |
| `artnet_listen.py` | Art-Net monitor on the PC; answers ArtPoll so SoundSwitch sends to it |
| `artnet_send.py --to <ip>` | Sends a test pattern (strands red / green / blue / white); `--lumina16 v1,v2,...` sends fixed LUMINA-16 values |
| `artnet_compare.py --s3 <ip>` | Compares what the sender decoded with what the PC received |
| `artnet_record.py --s3 <ip>` | Records SoundSwitch's channel values through the sender into a CSV |
| `soak.py --s3 <ip> --minutes 30` | Network soak: Art-Net, Wi-Fi, ESP-NOW, memory, ping |
| `show_soak.py --s3 <ip> --minutes 60` | Synthetic SoundSwitch show into the sender, logs both rooms' heartbeats and memory; restores settings |
| `strand_colors.py --host <ip>` | Steps a strand through off/red/green/blue/white and checks each colour on a webcam |
| `webcam_frame.py` | Grabs webcam frames of the strips |
| `tone_sweep.py <port>` | Plays tones (Windows default output → PCM1808) and logs what the boards measured |
| `audio_patterns.py --host <ip> <port>` | Plays silence, bass tone, kick patterns and left/right tones, and reports kicks and levels |

`tone_sweep.py` and `audio_patterns.py` play sound with `winsound`, so they're Windows-only.
