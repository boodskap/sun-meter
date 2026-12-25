// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include "../firmware/sun_meter/sun_logic.h"

using namespace sun;
static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

int main() {
  // Without a window: 1400 counts are a UV index of 1, and a lux is 1 / 0.6 counts
  Reading r = work({1400, 100000}, 1000, 1000);
  CHECK(r.uvIndex == 10 && r.light == 60000);
  r = work({0, 0}, 1000, 1000);
  CHECK(r.uvIndex == 0 && r.light == 0);
  // A window that lets a fifth of the UV through, at a UV index of 12
  CHECK(work({3360, 0}, 5000, 1000).uvIndex == 120);
  // Rounding, to the nearest tenth and the nearest lux
  CHECK(work({69, 0}, 1000, 1000).uvIndex == 0 && work({70, 0}, 1000, 1000).uvIndex == 1);
  CHECK(work({0, 1}, 1000, 1000).light == 1);
  // The largest counts and scale give the highest numbers allowed, not nonsense
  r = work({0xFFFFF, 0xFFFFF}, 1000000, 1000000);
  CHECK(r.uvIndex == 1000 && r.light == 500000);
  // Full sun, 120000 lux, fits into 18 bits without a window
  CHECK(120000 / 0.6 < 262143);

  const Reading told = {50, 80000};
  CHECK(!worthTelling({50, 80000}, told) && !worthTelling({59, 80000}, told) && !worthTelling({41, 80000}, told));
  CHECK(worthTelling({60, 80000}, told) && worthTelling({40, 80000}, told));
  CHECK(!worthTelling({50, 10}, told));  // a cloud that only takes the light

  std::printf(failures ? "%d checks failed\n" : "Sun logic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
