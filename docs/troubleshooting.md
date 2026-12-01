# Troubleshooting

Work from the bottom up: power and wiring, then the receiver, then the settings, then the network.

## The LEDs don't light

- **Power and ground:**
  - Is the 12 V supply on?
  - Is the strip's ground tied to the receiver's GND?
- **Receiver log:** does it say `Room 1 receiver` and then show packets arriving? If it says `Waiting for ESP-NOW packets...` forever, see "A room shows offline" below.
- **Setup → Strands:**
  - Is the strand **on**, with the right **pin** and **LED count**?
  - Does **Active strands** include it (4 to light room 2)?
- **Brightness:** is brightness above 0, and is the look not **Off**?
- **The data path:** level shifter powered, 330 Ω resistor, short data wire, and on WS2815 the BI pad tied to GND.

## Wrong colours

- **Red and green swapped:** change the LED type, or Setup → Colour calibration → Channel order.
- **Check with the test colours:** Setup → Colour calibration → **Test white** must look white, not pink or blue.
- **Colours shift toward the far end at full white:** that's voltage drop. Inject 12 V at the far end too.
- **Every look in one colour range:** that's a colour mood. Pick **Cycle**, or the look's own colours.

## Random flicker or single wrong pixels

- **Shorten the data wire.** Put the receiver next to the strip.
- **Check the level shifter and the ground.**

## A room shows offline, or loses packets

- **Look at the room's signal on the page.** Below about −78 dBm, move the sender closer or higher up.
- **Clear the antennas:** keep both boards' antenna ends away from metal and the LED supply.
- **Packet versions must match.** After a firmware update, update the sender and both receivers.

## The page doesn't open

- **Check the sender's serial log:** it should say `Wi-Fi connected.` and print the page address.
- **Same Wi-Fi:** the phone must be on the same network. Some guest networks block devices from seeing each other.
- **`lumina.local` doesn't work on some Android phones and networks.** Use the IP address.
- **Wi-Fi must be 2.4 GHz.** The ESP32 can't join 5 GHz-only networks.

## The audio meters don't move, or move in silence

- **Check the wiring:** PCM1808 on GPIO 38/39/40/41, MD0, MD1 and FMT to GND, common ground.
- **All zeros with music playing:** a dead module or a broken OUT wire. Swap the module.
- **Meters move in silence:** raise the floors (Setup → Audio input).
- **Meters barely move with music:** the input is too quiet. Use a line-level or fixed-level output ([hardware.md](hardware.md#audio-input-level)) rather than turning the gains way up. Gain can't remove noise.
- **Hum:** usually a ground loop between the audio source and the PC or LED supply.

## SoundSwitch doesn't see Lumina

- **Same subnet:** SoundSwitch and the sender must be on the same subnet. ArtPoll doesn't cross VLANs.
- **Turn on Art-Net output** in Preferences → Hardware, then assign **Lumina S3** to Universe One.
- **Check the sender:** `/api/artnet` shows whether frames arrive.
- **The look is frozen:** the track has no script. Use **Hybrid** or Auto.

## A wireless update fails

- **Firmware too old:** the receiver must already run this firmware (flash it once over USB).
- **Room offline:** check the room is online on the page before starting.
- **Password:** `LUMINA_OTA_PASSWORD` in your `secrets.h` must match the one the receiver was built with.
