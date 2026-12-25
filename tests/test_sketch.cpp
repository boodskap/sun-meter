// Runs the sketch itself against a pretend sensor chip on the I2C wires. Runs on a computer:
// tests/run.sh
#include <cstdio>
#include <cstdlib>

#include "sun_meter.ino"

static int failures_ = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures_++; } } while (0)

uint32_t fakeMs = 0;
uint16_t fakeBatteryMv = 4000;

// ---------- The pretend chip ----------

struct FakeChip {
  bool fitted = true, stuck = false;  // stuck: it answers, but never finishes a measurement
  uint8_t part = 0xB2;
  uint32_t uv = 0, light = 0;  // what it would count at the settings that the sketch should use

  bool powered = false;
  uint32_t poweredAt = 0, poweredFor = 0;
  bool hostClock = true, hostData = true;  // true: let go
  bool pullData = false;                   // the chip pulls the data wire down
  enum { kIdle, kAddress, kWrite, kRead } state = kIdle;
  int bits = 0, written = 0;
  uint8_t shift = 0, pointer = 0, reg[32] = {};
  bool acknowledging = false, fresh = false;
  uint32_t startedAt = 0;

  bool data() const { return powered && hostData && !pullData; }

  void power(bool on) {
    if (on && !powered) {
      poweredAt = fakeMs;
      state = kIdle;
      pullData = acknowledging = fresh = false;
      memset(reg, 0, sizeof(reg));
      reg[0x04] = 0x22;
      reg[0x05] = 0x01;
    }
    if (!on && powered) poweredFor += fakeMs - poweredAt;
    powered = on;
  }
  void wires(bool clock, bool dataWire) {
    const bool oldClock = hostClock, oldData = hostData;
    hostClock = clock;
    hostData = dataWire;
    if (!fitted || !powered || fakeMs - poweredAt < 10) return;
    if (oldClock && clock && oldData && !dataWire) {  // start
      state = kAddress;
      bits = 0;
      acknowledging = pullData = false;
      return;
    }
    if (oldClock && clock && !oldData && dataWire) {  // stop
      state = kIdle;
      return;
    }
    if (!oldClock && clock) rise();
    if (oldClock && !clock) fall();
  }

 private:
  // Counts only come out right if gain and resolution are the ones that the sketch reckons with.
  void finish() {
    const uint8_t control = reg[0x00];
    if (stuck || !(control & 0x02)) return;
    const bool isUv = control & 0x08;
    const int resolution = reg[0x04] >> 4 & 7;
    const uint32_t takes = resolution == 0 ? 400 : resolution == 2 ? 100 : 25;
    if (fakeMs - startedAt < takes) return;
    const bool rightSetting = isUv ? resolution == 0 && reg[0x05] == 4 : resolution == 2 && reg[0x05] == 0;
    const uint32_t counts = rightSetting ? (isUv ? uv : light) : 7;
    const uint8_t at = isUv ? 0x10 : 0x0D;
    for (int i = 0; i < 3; i++) reg[at + i] = counts >> 8 * i;
    fresh = true;
    startedAt = fakeMs;
  }
  uint8_t output() {
    finish();
    if (pointer == 0x06) return part;
    if (pointer == 0x07) return fresh ? 0x08 : 0;
    return reg[pointer & 31];
  }
  void rise() {
    if (state == kIdle || acknowledging) {
      if (state == kRead && acknowledging && hostData) state = kIdle;  // the host has had enough
      return;
    }
    if (state != kRead) shift = shift << 1 | hostData;
    bits++;
  }
  void fall() {
    if (state == kIdle) {
      pullData = false;
      return;
    }
    if (acknowledging) {
      acknowledging = pullData = false;
      bits = 0;
      if (state == kAddress) {
        state = shift & 1 ? kRead : kWrite;
        written = 0;
      } else if (state == kRead) {
        pointer++;
      }
      if (state == kRead) offer();
      return;
    }
    if (bits < 8) {
      if (state == kRead) offer();
      return;
    }
    acknowledging = true;
    pullData = false;
    if (state == kAddress) {
      if (shift >> 1 != 0x53) {
        state = kIdle;
        acknowledging = false;
        return;
      }
      pullData = true;
    } else if (state == kWrite) {
      if (written++ == 0) pointer = shift;
      else store(pointer++, shift);
      pullData = true;
    } else if (pointer == 0x07) {
      fresh = false;  // reading the status clears it
    }
  }
  void store(uint8_t at, uint8_t value) {
    reg[at & 31] = value;
    if (at == 0) startedAt = fakeMs;
  }
  uint8_t sending = 0;
  void offer() {
    if (bits == 0) sending = output();
    pullData = !(sending >> (7 - bits) & 1);
  }
};
static FakeChip chip;

static uint8_t mode[8] = {}, level[8] = {};
static void apply() {
  chip.power(mode[D0] == OUTPUT_H0H1 && level[D0] == HIGH);
  // Unpowered, the pull-ups are at 0 V. Nobody may push a wire up, or it would feed the chip.
  CHECK(!(mode[D6] == OUTPUT && level[D6] == HIGH) && !(mode[D7] == OUTPUT && level[D7] == HIGH));
  chip.wires(mode[D6] != OUTPUT && mode[D6] != INPUT_PULLDOWN, mode[D7] != OUTPUT && mode[D7] != INPUT_PULLDOWN);
}
void pinMode(uint8_t pin, uint8_t m) { mode[pin] = m; apply(); }
void digitalWrite(uint8_t pin, uint8_t l) { level[pin] = l; apply(); }
int digitalRead(uint8_t pin) { return pin == D7 && chip.data() ? HIGH : LOW; }

// ---------- The sensor's life ----------

static int earlyReports = 0;
static bool receiverThere = true;
static sensorlink::Report round() {
  sensorlink::Report r;
  measure(r, 25);
  reported(receiverThere);
  return r;
}
// Sleeps as sensor_node.h does. The report of an early wake is sent at once.
static void sleepMinutes(uint32_t minutes) {
  const uint32_t start = millis();
  while (millis() - start < minutes * 60000) {
    if (reportNow()) {
      earlyReports++;
      round();
    }
    delay(2000);
  }
}
static int32_t value(const sensorlink::Report& r, uint8_t code) { return r.values.get(code, -9999); }
// Sets the sky as it looks through the window that config.h assumes
static void sky(double uvIndex, double lux) {
  chip.uv = static_cast<uint32_t>(uvIndex * 1400 * 1000 / setting(sensorlink::kScale) + 0.5);
  chip.light = static_cast<uint32_t>(lux / 0.6 * 1000 / LIGHT_PER_MILLE + 0.5);
}
static bool near(int32_t a, int32_t b, int32_t by) { return a >= b - by && a <= b + by; }

int main() {
  setup();
  // Noon in April, evening and night
  sky(12.4, 110000);
  sensorlink::Report r = round();
  CHECK(r.values.list[0].code == sensorlink::kUvIndex && r.values.list[0].value == 124);
  CHECK(r.values.list[1].code == sensorlink::kLight && near(r.values.list[1].value, 110000, 3));
  CHECK(value(r, sensorlink::kSensorFault) == 0);
  CHECK(!chip.powered);
  sky(0.3, 4000);
  r = round();
  CHECK(value(r, sensorlink::kUvIndex) == 3 && near(value(r, sensorlink::kLight), 4000, 3));
  sky(0, 0);
  r = round();
  CHECK(value(r, sensorlink::kUvIndex) == 0 && value(r, sensorlink::kLight) == 0 && value(r, sensorlink::kSensorFault) == 0);

  // A steady sky: no early reports, and power for less than a second at each look
  sky(5, 60000);
  round();
  chip.poweredFor = 0;
  sleepMinutes(60);
  CHECK(chip.poweredFor > 0 && chip.poweredFor < 12 * 1000);
  CHECK(earlyReports == 0);

  // The morning goes on: told when the index has moved by 1, and only once
  sky(5.8, 70000);
  sleepMinutes(11);
  CHECK(earlyReports == 0);
  sky(6.1, 75000);
  sleepMinutes(6);
  CHECK(earlyReports == 1);
  sleepMinutes(60);
  CHECK(earlyReports == 1);
  // A thin cloud takes light but hardly any UV
  sky(5.6, 30000);
  sleepMinutes(11);
  CHECK(earlyReports == 1);

  // The receiver is off: one try for each look, not one every two seconds
  earlyReports = 0;
  receiverThere = false;
  sky(9, 100000);
  sleepMinutes(31);
  CHECK(earlyReports >= 5 && earlyReports <= 7);
  receiverThere = true;
  sleepMinutes(6);
  earlyReports = 0;
  sleepMinutes(30);
  CHECK(earlyReports == 0);

  // A wire comes off: after three failed readings it says so, and gives no old numbers
  chip.fitted = false;
  sleepMinutes(9);
  CHECK(earlyReports == 0);
  sleepMinutes(8);
  CHECK(earlyReports == 1);
  r = round();
  CHECK(value(r, sensorlink::kSensorFault) == 1 && !r.values.find(sensorlink::kUvIndex) && !r.values.find(sensorlink::kLight));
  CHECK(!chip.powered);
  chip.fitted = true;
  sleepMinutes(6);
  CHECK(earlyReports == 2 && value(round(), sensorlink::kSensorFault) == 0);
  // Another chip at the same address, and one that hangs, are not believed
  chip.part = 0x51;
  CHECK(!round().values.find(sensorlink::kUvIndex));
  chip.part = 0xB2;
  chip.stuck = true;
  const uint32_t before = millis();
  CHECK(!round().values.find(sensorlink::kUvIndex) && millis() - before < 3000);
  chip.stuck = false;
  CHECK(value(round(), sensorlink::kUvIndex) == 90);

  // A weak battery is left alone between the hourly reports
  fakeBatteryMv = 3500;
  sleepMinutes(10);
  chip.poweredFor = 0;
  sky(2, 9000);
  sleepMinutes(60);
  CHECK(chip.poweredFor == 0);

  std::printf(failures_ ? "%d checks failed\n" : "Sketch: all checks passed\n", failures_);
  return failures_ ? EXIT_FAILURE : EXIT_SUCCESS;
}
