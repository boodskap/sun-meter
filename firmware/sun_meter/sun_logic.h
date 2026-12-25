// What the sun meter works out: the UV index and the light from the chip's counts, and whether they
// have changed so much that it should be told at once. It uses no Arduino code, so it can also be
// tested on a computer.
#pragma once
#include <stdint.h>

namespace sun {

// What the chip counted: UV at 18 times gain and 20 bits, light at no gain and 18 bits.
struct Counts {
  uint32_t uv, light;
};

struct Reading {
  int32_t uvIndex;  // tenths
  int32_t light;    // lux
};

// Counts for a UV index of 1, without a window. Lite-On's data sheet said 2300 at first, and 1400
// since 2023. A calibrated scale makes up for the difference.
constexpr int64_t kCountsPerIndex = 1400;

// a / b, rounded, for numbers that are not negative
inline int32_t divide(int64_t a, int64_t b) { return static_cast<int32_t>((a + b / 2) / b); }

// The scales make up for the window, in thousandths.
inline Reading work(const Counts& c, int32_t uvPerMille, int32_t lightPerMille) {
  Reading r;
  r.uvIndex = divide(static_cast<int64_t>(c.uv) * 10 * uvPerMille, kCountsPerIndex * 1000);
  // lux = 0.6 x counts at this gain and resolution
  r.light = divide(static_cast<int64_t>(c.light) * 6 * lightPerMille, 10 * 1000);
  // Far more than the sun can give, even while the window is off to calibrate it. Keeps the numbers
  // readable when a setting is wrong.
  if (r.uvIndex > 1000) r.uvIndex = 1000;
  if (r.light > 500000) r.light = 500000;
  return r;
}

// Whether the UV index has moved by a whole step since the last report that arrived. The light
// alone is no reason, because it changes with every cloud.
constexpr int32_t kTellIndex = 10;  // tenths

inline bool worthTelling(const Reading& now, const Reading& told) {
  const int32_t change = now.uvIndex - told.uvIndex;
  return change >= kTellIndex || change <= -kTellIndex;
}

}  // namespace sun
