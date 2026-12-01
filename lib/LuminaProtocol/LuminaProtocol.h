// Lumina ESP-NOW protocol shared by the S3 sender and the WROOM receiver.
// Both boards must compile against this one definition (packet version 13; receivers still accept 12).
#pragma once

#include <stddef.h>
#include <stdint.h>

static constexpr uint16_t PACKET_MAGIC = 0xA17D;
static constexpr uint8_t PACKET_VERSION = 13;
// Version 12 packets (107 bytes) are version 13 without its last five bytes. Receivers take both,
// filling the missing fields with packet_v12_defaults(), so rooms can be updated before the S3.
static constexpr uint8_t PACKET_VERSION_V12 = 12;
static constexpr uint8_t PACKET_SIZE_V12 = 107;
static constexpr uint8_t MAX_STRANDS = 4;
static constexpr uint8_t CELLS_MODE = 39;     // receiver draws the latest SoundSwitch cell frame (Phase 15)
static constexpr uint8_t LED_MODE_MAX = 52;  // highest render mode (52 DnB Split Original; 46-51 Club; 40-45 Halloween; 32-39 Phase 14; IDs never renumbered)
// DnB Split exactly as it was before the DJ-feedback page (owner, 2026-11-09): mode 28's drawing with no colour mood
// and a white Kick Flash, whatever the strand's mood and strobe colour say.
static constexpr uint8_t DNB_SPLIT_ORIGINAL_MODE = 52;

enum LedType : uint8_t {
  LED_TYPE_WS2815_WS2812_RGB_800 = 0,
  LED_TYPE_WS2811_RGB_800 = 1,
  LED_TYPE_WS2811_GRB_800 = 2,
  LED_TYPE_WS2811_RGB_400 = 3,
  LED_TYPE_SK6812_RGB_GRB = 4,
  LED_TYPE_SK6812_RGBW_GRBW = 5,
  LED_TYPE_SK6812_RGBW_RGBW = 6
};

// Logical RGB -> native strip Color(r,g,b) argument order.
// This is for color calibration without touching LED wiring.
enum ColorMap : uint8_t {
  COLOR_MAP_RGB = 0,
  COLOR_MAP_RBG = 1,
  COLOR_MAP_GRB = 2,
  COLOR_MAP_GBR = 3,
  COLOR_MAP_BRG = 4,
  COLOR_MAP_BGR = 5
};

struct __attribute__((packed)) StrandSettings {
  uint8_t enabled;      // 0/1
  uint8_t mode;         // LED pattern number
  uint8_t brightness;   // strand brightness 0-255
  uint8_t hue;          // base hue 0-255
  uint8_t saturation;   // saturation 0-255
  uint8_t speed;        // animation speed 0-255
  uint8_t density;      // twinkle/fill/density 0-255
  uint8_t sensitivity;  // how much audio affects this strand 0-255
  uint8_t strobe;       // strobe strength/decay 0-255
  uint8_t twinkle;      // twinkle/glitter amount 0-255
  uint8_t direction;    // 0 forward, 1 reverse, 2 mirror/center
  uint8_t pin;          // LED receiver GPIO pin, assigned from browser
  uint8_t ledType;      // browser-selected LED chipset/color order
  uint8_t strobeColor;  // strobe-type flashes: 0 = white, else hue + 1 (was a zero-filled reserved byte)
  uint16_t ledCount;    // active LED count for this strand, assigned from browser
  uint8_t moodFrom;     // colour mood hue range, moodFrom -> moodTo; equal = no mood
  uint8_t moodTo;       // (both were a zero-filled reserved uint16_t)
};

struct __attribute__((packed)) AudioLedPacket {
  uint16_t magic;
  uint8_t version;
  uint8_t size;

  uint16_t sequence;
  uint32_t ms;

  uint8_t volume;
  uint8_t bass;
  uint8_t mid;
  uint8_t treble;
  uint8_t left;
  uint8_t right;
  uint8_t beat;       // 255 during beat hold, else 0
  uint8_t clip;
  uint8_t beatPulse;  // increments once for every detected beat
  uint8_t globalBrightness;
  uint8_t globalHue;
  uint8_t activeStrands; // how many strand slots the receiver should use, 1-4
  uint8_t flags;         // bit0=onset candidate, bit1=tempo-assisted candidate
  uint16_t maxLedsPerStrand; // browser-set safety/config cap

  // LED color calibration. The receiver applies this before writing pixels.
  uint8_t colorMap;      // 0 RGB, 1 RBG, 2 GRB, 3 GBR, 4 BRG, 5 BGR
  uint8_t redScale;      // 0-255 logical red correction
  uint8_t greenScale;    // 0-255 logical green correction
  uint8_t blueScale;     // 0-255 logical blue correction
  uint8_t gamma10;       // 10=1.0, 22=2.2, etc.

  // Beat diagnostics used by the receiver's Beat Tracker LED mode.
  // These replace three previously-unused reserved bytes, so packet layout
  // remains compact while PACKET_VERSION distinguishes the new semantics.
  uint8_t beatConfidence; // 0-255, adaptive onset score
  uint8_t beatPhase;      // 0-255, phase from one accepted beat to the next
  uint8_t beatBpm;        // integer BPM, 0 when tempo is not locked

  StrandSettings strand[MAX_STRANDS];

  // Sender's current Wi-Fi/ESP-NOW channel (1-13), so the receiver can lock
  // straight to it. 0 = unknown (older senders); the receiver then surveys.
  // Was the low byte of a zero-filled reserved field, so packet version 12 holds.
  uint8_t senderChannel;
  // Rig-wide Kick Flash overlay strength (0 = off), Phase 14. Was a zero-filled
  // reserved byte, so packet version 12 holds and older receivers ignore it.
  uint8_t kickFlash;

  // ---- version 13 (owner, 2026-11-09) ----
  // The Strobe button, after strobe sensitivity: 1 = whole-strip flashes may run (the strip flashes on
  // every kick, and the Strobe / Drop Strobe / Beat Strobe looks). Flash looks' own small flashes don't
  // need it; flags bit 7 now means "flashing allowed" (Setup's kill switch).
  uint8_t fullStrobe;
  // Brightness of every strobe-type flash (flash looks, the full-strip strobe, gated kick looks), 0-255.
  uint8_t strobeLevel;
  // Band gains for the split looks (DnB Split, DnB Split Original, Split Mirror, Split Strobe):
  // bass, mid, high. EQ_FLAT (128) = 100 %, 0 = band off, 255 = about 200 %.
  uint8_t eq[3];
};

static constexpr uint8_t EQ_FLAT = 128;
static inline uint8_t eq_apply(uint8_t value, uint8_t gain) {
  const uint16_t v = (uint16_t)(((uint32_t)value * gain) / EQ_FLAT);
  return (uint8_t)(v > 255 ? 255 : v);
}

// Strobe colour and colour mood (DJ feedback, 2026-10-31). They use three strand bytes that older
// senders and saved configs leave at zero, which reads as a white strobe and no mood, so packet
// version 12 holds and older receivers ignore them.
//   strobeColor: the Strobe button's whole-strip flash and the SoundSwitch kick looks flash in this colour.
//               (Since 2026-11-09 the flash looks use the look's colour, so moods recolour them.)
//   moodFrom/moodTo: the look's colours are folded into this hue range on the receiver (lib/Mood).
static inline bool strobe_color_is_white(uint8_t code) { return code == 0; }
static inline uint8_t strobe_color_hue(uint8_t code) { return (uint8_t)(code - 1U); }
static inline uint8_t strobe_color_code(uint8_t hue) { return (uint8_t)(hue == 255 ? 255 : hue + 1U); }

static_assert(sizeof(AudioLedPacket) < 250, "AudioLedPacket must fit in an ESP-NOW v1 payload");
static_assert(sizeof(StrandSettings) == 18, "StrandSettings layout changed; update PACKET_VERSION on both boards");
static_assert(sizeof(AudioLedPacket) == 112, "AudioLedPacket layout changed; update PACKET_VERSION on both boards");
static_assert(offsetof(AudioLedPacket, fullStrobe) == PACKET_SIZE_V12, "version 12 must stay a prefix of version 13");

// What a version 12 sender meant for the version 13 fields: whole-strip flashes followed its strobe
// bit (the button), full-brightness flashes, flat EQ.
static inline void packet_v12_defaults(AudioLedPacket &p) {
  p.fullStrobe = (p.flags & 0x80) ? 1 : 0;
  p.strobeLevel = 255;
  p.eq[0] = p.eq[1] = p.eq[2] = EQ_FLAT;
}

// ------------------------------------------------------------
// Cell frames (Phase 15): colours of a multi-cell SoundSwitch fixture, sent as a
// second ESP-NOW packet type next to AudioLedPacket. Variable length: an 8-byte
// header plus 3 bytes per cell carried. Up to 150 cells (900 LEDs / 6) in at most
// two packets per frame. Receivers that only know AudioLedPacket drop it by length.
// ------------------------------------------------------------
static constexpr uint16_t CELL_PACKET_MAGIC = 0xA17E;
static constexpr uint8_t CELL_PACKET_VERSION = 1;
static constexpr uint8_t MAX_CELLS = 150;
static constexpr uint8_t CELLS_PER_PACKET = 80;
static constexpr uint8_t CELL_HEADER_BYTES = 8;

struct __attribute__((packed)) CellPacket {
  uint16_t magic;
  uint8_t version;
  uint8_t totalCells;  // cells in the whole frame (1..MAX_CELLS)
  uint8_t firstCell;   // index of rgb[0] within the frame
  uint8_t count;       // cells carried here (1..CELLS_PER_PACKET)
  uint16_t frameId;    // groups the parts of one frame
  uint8_t rgb[CELLS_PER_PACKET * 3];
};

static_assert(sizeof(CellPacket) == CELL_HEADER_BYTES + CELLS_PER_PACKET * 3, "CellPacket layout changed");
static_assert(sizeof(CellPacket) <= 250, "CellPacket must fit in an ESP-NOW v1 payload");

static inline uint16_t cell_packet_bytes(uint8_t count) { return (uint16_t)(CELL_HEADER_BYTES + count * 3U); }

// ------------------------------------------------------------
// Receiver heartbeat (Phase 16): each room receiver tells the S3 it is alive, about once a
// second, over ESP-NOW broadcast (the only packet that travels receiver -> sender).
// ------------------------------------------------------------
static constexpr uint16_t HEARTBEAT_MAGIC = 0xA17F;
static constexpr uint8_t HEARTBEAT_VERSION = 2;  // v2 adds flags and the update-mode IP

struct __attribute__((packed)) HeartbeatPacket {
  uint16_t magic;
  uint8_t version;
  uint8_t room;        // 1 or 2
  uint32_t uptimeMs;   // since the receiver booted
  uint32_t good;       // state packets received since boot
  uint32_t lost;       // state packets missed (sequence gaps) since boot
  uint32_t bad;        // packets rejected since boot
  uint16_t fps;        // frames rendered in the last second
  uint16_t count[2];   // LEDs driven on the room's two outputs
  uint8_t channel;     // Wi-Fi channel it is locked to (0 = scanning)
  int8_t rssi;         // signal of the last packet from the S3, dBm
  uint8_t flags;       // HEARTBEAT_FLAG_*
  uint8_t reserved;
  uint32_t ip;         // IPv4 while in update mode on Wi-Fi (0 = none)
};

static_assert(sizeof(HeartbeatPacket) == 34, "HeartbeatPacket layout changed");

static constexpr uint8_t HEARTBEAT_FLAG_UPDATING = 0x01;  // in update mode
static constexpr uint8_t HEARTBEAT_FLAG_WIFI = 0x02;      // joined the home Wi-Fi (update server reachable)

// Sender -> receiver commands (Phase 16). Broadcast; only the named room acts.
static constexpr uint16_t COMMAND_MAGIC = 0xA180;
static constexpr uint8_t COMMAND_VERSION = 1;
static constexpr uint8_t COMMAND_UPDATE_MODE = 1;  // join Wi-Fi and accept a firmware upload

struct __attribute__((packed)) CommandPacket {
  uint16_t magic;
  uint8_t version;
  uint8_t room;      // 1 or 2
  uint8_t command;   // COMMAND_*
  uint8_t reserved;
  uint16_t nonce;
};

static_assert(sizeof(CommandPacket) == 8, "CommandPacket layout changed");

// ------------------------------------------------------------
// Strobe safety (Phase 12, docs/how-it-works.md). Carried in AudioLedPacket.flags:
//   bits 0-1: beat diagnostics (unchanged)
//   bits 4-6: low 3 bits of (max flash rate - 1)
//   bit 3:    high bit of (max flash rate - 1), added in Phase 14 (rates 9..16)
//   bit 7:    flashing allowed (0 = all flash effects suppressed). Up to version 12 this was the
//             Strobe button; from version 13 it is Setup's "Flashing looks" safety switch, and the
//             button drives AudioLedPacket.fullStrobe instead. The rate cap applies either way.
// Older senders leave bits 3-7 at 0, which reads as "strobe disabled": the safe default.
// Older receivers ignore bit 3, so they cap a 9-15/s rate lower, never higher.
// ------------------------------------------------------------
static constexpr uint8_t STROBE_FLAG_ENABLED = 0x80;
static constexpr uint8_t STROBE_RATE_SHIFT = 4;
static constexpr uint8_t STROBE_RATE_MASK = 0x70;
static constexpr uint8_t STROBE_RATE_HIGH_BIT = 0x08;
static constexpr uint8_t STROBE_DEFAULT_HZ = 3;
// Hard ceiling, owner decision 2026-10-15 (was 8). It sits inside the 3-30 Hz
// photosensitive band: the venue is signposted, strobe is off at boot, default 3/s.
static constexpr uint8_t STROBE_MAX_HZ = 15;

static inline uint8_t strobe_clamp_hz(uint8_t hz) {
  return hz < 1 ? 1 : (hz > STROBE_MAX_HZ ? STROBE_MAX_HZ : hz);
}

static inline uint8_t strobe_encode_flags(uint8_t flags, bool enabled, uint8_t maxHz) {
  flags &= (uint8_t)~(STROBE_FLAG_ENABLED | STROBE_RATE_MASK | STROBE_RATE_HIGH_BIT);
  const uint8_t r = (uint8_t)(strobe_clamp_hz(maxHz) - 1);
  flags |= (uint8_t)(((r & 0x07) << STROBE_RATE_SHIFT) & STROBE_RATE_MASK);
  if (r & 0x08) flags |= STROBE_RATE_HIGH_BIT;
  if (enabled) flags |= STROBE_FLAG_ENABLED;
  return flags;
}

static inline bool strobe_enabled(uint8_t flags) { return (flags & STROBE_FLAG_ENABLED) != 0; }

static inline uint8_t strobe_max_hz(uint8_t flags) {
  uint8_t r = (uint8_t)((flags & STROBE_RATE_MASK) >> STROBE_RATE_SHIFT);
  if (flags & STROBE_RATE_HIGH_BIT) r |= 0x08;
  return (uint8_t)(r + 1);
}

// Minimum time between flash onsets for the packet's strobe state.
static inline uint32_t strobe_min_interval_ms(uint8_t flags) { return 1000U / strobe_max_hz(flags); }

// True if a flash may start now, given the last flash onset (0 = never flashed).
static inline bool strobe_allow_flash(uint8_t flags, uint32_t nowMs, uint32_t lastFlashMs) {
  if (!strobe_enabled(flags)) return false;
  return lastFlashMs == 0 || nowMs - lastFlashMs >= strobe_min_interval_ms(flags);
}

// One flash timer for the whole rig: a viewer sees all strands at once, so the cap
// applies to flash *events*, not per strand. Strands that trigger within
// STROBE_SAME_EVENT_MS of the current event join it (they flash together).
static constexpr uint32_t STROBE_SAME_EVENT_MS = 20;

struct StrobeGate {
  uint32_t lastEventMs;  // 0 = no flash yet
  uint32_t events;       // flash events started (diagnostic)
};

// True if this strand may start a flash now; counts a new event when it opens one.
static inline bool strobe_gate_allow(StrobeGate &g, uint8_t flags, uint32_t nowMs) {
  if (!strobe_enabled(flags)) return false;
  if (g.lastEventMs != 0 && nowMs - g.lastEventMs < STROBE_SAME_EVENT_MS) return true;  // same event
  if (!strobe_allow_flash(flags, nowMs, g.lastEventMs)) return false;
  g.lastEventMs = nowMs;
  g.events++;
  return true;
}

