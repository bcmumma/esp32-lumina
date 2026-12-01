// Colour moods (DJ feedback, 2026-10-31). A mood is a hue range on the receiver's colour wheel
// (6 x 43 steps: red 0, yellow 43, green 86, cyan 128, blue 171, magenta 213), carried per strand in
// StrandSettings.moodFrom/moodTo. The receiver folds every look colour into the range, so any look
// keeps its shapes and motion but only shows the mood's colours. Pure logic, no Arduino.
#pragma once

#include <stdint.h>

#include "LuminaProtocol.h"

namespace mood {

// One full sweep of the drift (from one end of the range to the other and back) takes about 20 s.
constexpr uint32_t kDriftStepMs = 78;  // 256 steps x 78 ms = 20 s

inline bool active(const StrandSettings &st) { return st.moodFrom != st.moodTo; }

// Width of the range going up the wheel from moodFrom (wraps past red, e.g. 230 -> 24).
inline uint8_t span(const StrandSettings &st) { return (uint8_t)(st.moodTo - st.moodFrom); }

// Wheel offset that slowly turns all colours, from the S3's clock so both rooms stay in step.
inline uint8_t drift(uint32_t senderMs) { return (uint8_t)(senderMs / kDriftStepMs); }

// Triangle fold: hue 0 (+drift) lands on moodFrom, hue 128 on moodTo, and back again, so a turning
// hue sweeps smoothly between the two ends with no jump.
inline uint8_t fold(uint8_t from, uint8_t width, uint8_t hue, uint8_t driftValue) {
  const uint8_t u = (uint8_t)(hue + driftValue);
  const uint8_t t = (u & 0x80U) ? (uint8_t)(255U - ((u & 0x7FU) << 1U)) : (uint8_t)((u & 0x7FU) << 1U);
  return (uint8_t)(from + (uint8_t)(((uint16_t)t * width + 127U) / 255U));
}

inline uint8_t fold(const StrandSettings &st, uint8_t hue, uint8_t driftValue) {
  return fold(st.moodFrom, span(st), hue, driftValue);
}

// Under a mood, colours stay vivid: a pale strand colour (low saturation) still shows the mood.
constexpr uint8_t kMinSaturation = 200;

// Mood cycle (owner, 2026-11-21): with no mood picked ("Cycle" on the page), the receiver steps
// through the page's moods in this order, holding each and fading to the next, on the S3's clock so
// both rooms stay in step. Keep this list and its order the same as MOODS in index.html.
struct Range { uint8_t from; uint8_t span; };
constexpr uint8_t kMoods[][2] = {
  {0, 24},     // Red-Orange
  {16, 44},    // Orange-Yellow
  {40, 90},    // Yellow-Green
  {86, 130},   // Green-Cyan
  {128, 171},  // Cyan-Blue
  {165, 200},  // Blue-Purple
  {187, 193},  // Purple
  {227, 233},  // Pink
  {225, 0},    // Pink-Red (wraps past red)
};
constexpr uint8_t kMoodCount = sizeof(kMoods) / sizeof(kMoods[0]);
constexpr uint32_t kCycleHoldMs = 15000;  // each mood shows on its own for 15 s
constexpr uint32_t kCycleFadeMs = 5000;   // then slides into the next over 5 s (9 moods = 3 min)

// Moves a hue end the short way round the wheel (no end ever travels 128 steps or more).
inline uint8_t slide(uint8_t a, uint8_t b, uint32_t t, uint32_t total) {
  const int16_t d = (int8_t)(uint8_t)(b - a);
  return (uint8_t)(a + (int16_t)(d * (int32_t)t / (int32_t)total));
}

inline Range cycle(uint32_t senderMs) {
  const uint32_t period = kCycleHoldMs + kCycleFadeMs;
  const uint8_t i = (uint8_t)((senderMs / period) % kMoodCount);
  const uint8_t j = (uint8_t)((i + 1U) % kMoodCount);
  const uint32_t phase = senderMs % period;
  uint8_t from = kMoods[i][0], to = kMoods[i][1];
  if (phase > kCycleHoldMs) {
    const uint32_t t = phase - kCycleHoldMs;
    from = slide(kMoods[i][0], kMoods[j][0], t, kCycleFadeMs);
    to = slide(kMoods[i][1], kMoods[j][1], t, kCycleFadeMs);
  }
  return {from, (uint8_t)(to - from)};
}

// The range a strand's colours fold into: its own mood, or the cycle when it has none.
inline Range range(const StrandSettings &st, uint32_t senderMs) {
  if (active(st)) return {st.moodFrom, span(st)};
  return cycle(senderMs);
}

}  // namespace mood
