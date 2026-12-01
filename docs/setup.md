# Setup

## 1. Tools

- **[PlatformIO](https://platformio.org/install):** the VS Code extension or the `pio` CLI. The first build downloads the ESP32 platform (pioarduino, Arduino-ESP32 3.3 on ESP-IDF 5.5), so allow a few minutes.
- **Python 3**, only for the PC tools ([tools.md](tools.md)).
- **USB drivers** for your boards' USB-serial chips (CH343 and CP210x are common).

## 2. Wi-Fi settings

```sh
cp include/secrets.example.h include/secrets.h
```

Edit `include/secrets.h`:

| Setting | What to put |
|---|---|
| `LUMINA_WIFI_SSID`, `LUMINA_WIFI_PASS` | Your **2.4 GHz** Wi-Fi |
| `LUMINA_USE_STATIC_IP` | `true` for a fixed address (recommended: SoundSwitch and bookmarks keep working), or `false` for DHCP |
| `LUMINA_LOCAL_IP`, `LUMINA_GATEWAY`, `LUMINA_SUBNET`, `LUMINA_DNS1`, `LUMINA_DNS2` | Comma-separated octets, e.g. `192, 168, 1, 99`. Pick an address outside your router's DHCP pool, or reserve it there |
| `LUMINA_OTA_PASSWORD` | A password of your choice for wireless receiver updates |

`secrets.h` is gitignored. Don't commit it.

## 3. Build and flash

Plug each board into the PC in turn. Find its port: `pio device list`, or Device Manager on Windows.

```sh
pio run -e sender -t upload --upload-port <port>            # ESP32-S3 sender
pio run -e receiver -t upload --upload-port <port>          # room 1 receiver
pio run -e receiver_room2 -t upload --upload-port <port>    # room 2 receiver (optional)
```

- **Flash the S3 through its UART USB socket.** If the native USB socket's pins are in use, it can't be flashed that way.
- **If an upload won't start,** hold **BOOT**, tap **RESET**, then let go of BOOT.

## 4. First boot

Watch the sender's log at 115200 baud (`pio device monitor -b 115200 -p <port>`). It should show:

```text
Connecting to 2.4 GHz Wi-Fi: <your network>
Wi-Fi connected.
Controller page: http://<sender IP>
Wi-Fi / ESP-NOW channel: <n>
mDNS page: http://lumina.local
Web server started
```

Each receiver logs `Room 1 receiver ...` (or `Room 2`), then `Waiting for ESP-NOW packets...`. It locks onto the sender's channel within a few seconds.

## 5. Open the page and set up the strands

1. **Open the page** on a phone or PC on the same Wi-Fi: `http://lumina.local/` or `http://<sender IP>/`.
2. **Setup → Strands:**
   - set **Active strands** (2 for one room, 4 for two);
   - for each strand: on/off, data pin, LED count and LED type.

   A fresh install lights only 10 LEDs on strand 1.
3. **Setup → Colour calibration:** use **Test red / green / blue / white** to check the colour order. White must look white.
4. **Setup → Power & safety:** set a **Brightness cap** if your supply is tight.
5. **Live:** pick a look and play music.

Everything saves by itself about 3 seconds after a change.

## 6. Tune the audio

With your real audio source connected, open **Setup → Audio input**:

1. **Silence first:** stop the music. Raise each **floor** until its meter sits at 0.
2. **Then music:** play a typical track and set the **gains** so the meters move through most of their range without pinning.
3. **Name the profile** with **Rename**, e.g. "DJ controller". If you have a second input, tap the other profile button and tune it the same way.

[using.md](using.md#audio-input-and-profiles) explains each control.

## 7. Updating the receivers over Wi-Fi

Once a receiver runs this firmware (flashed once over USB), it can be updated without unplugging it:

```sh
python tools/ota_update.py --s3 <sender IP> --room 1
python tools/ota_update.py --s3 <sender IP> --room 2
```

The script:
- builds the right firmware;
- asks the sender to put that room into update mode, so the receiver joins your Wi-Fi for 10 minutes and keeps running the show meanwhile;
- uploads the new firmware with `LUMINA_OTA_PASSWORD`;
- waits for the room to check back in.

The sender itself still updates over USB.

## 8. Run the unit tests (optional)

The tests run on the S3 itself:

```sh
pio test -e sender_test --upload-port <port> --test-port <port>
pio run -e sender -t upload --upload-port <port>     # put the normal firmware back afterwards
```
