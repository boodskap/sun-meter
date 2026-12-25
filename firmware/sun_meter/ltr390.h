// Reads a Lite-On LTR390-UV board: UV light, and then visible light. The board gets its power from a
// pin, so it takes nothing between readings and starts afresh each time. The radio uses the XIAO's
// usual I2C pins, so this speaks I2C on two others, slowly and in plain code. The board's own
// pull-up resistors are needed.
#pragma once
#include <Arduino.h>

#include "sun_logic.h"

class Ltr390 {
 public:
  Ltr390(uint8_t power, uint8_t clock, uint8_t data) : power_(power), clock_(clock), data_(data) {}

  void begin() { off(); }

  // Takes about 0.7 seconds.
  bool read(sun::Counts& out) {
    for (int attempt = 0; attempt < 2; attempt++) {
      on();
      const bool good = isLtr390() && convert(kUv, out.uv) && convert(kLight, out.light);
      off();
      if (good) return true;
    }
    return false;
  }

 private:
  static constexpr uint8_t kAddress = 0x53;
  enum Register : uint8_t { kControl = 0x00, kRate = 0x04, kGain = 0x05, kPart = 0x06, kStatus = 0x07, kLightData = 0x0D, kUvData = 0x10 };
  struct Mode {
    uint8_t control, rate, gain, data;
    uint16_t longestMs;
  };
  // UV: 18 times gain, 20 bits in 400 ms. That is how the data sheet states its UV sensitivity.
  static constexpr Mode kUv = {0x0A, 0x04, 0x04, kUvData, 700};
  // Light: no gain, 18 bits in 100 ms, so that full sun without a window still fits
  static constexpr Mode kLight = {0x02, 0x22, 0x00, kLightData, 300};

  bool isLtr390() {
    uint8_t part;
    return readRegisters(kPart, &part, 1) && part >> 4 == 0xB;
  }

  bool convert(const Mode& mode, uint32_t& counts) {
    uint8_t bytes[3];
    // Stop, set up, and read the status once, which clears the "ready" of an older result.
    if (!writeRegister(kControl, 0) || !writeRegister(kRate, mode.rate) || !writeRegister(kGain, mode.gain)) return false;
    if (!readRegisters(kStatus, bytes, 1) || !writeRegister(kControl, mode.control)) return false;
    const uint32_t start = millis();
    do {
      if (millis() - start > mode.longestMs) return false;
      delay(20);
      if (!readRegisters(kStatus, bytes, 1)) return false;
    } while (!(bytes[0] & 0x08));
    if (!readRegisters(mode.data, bytes, 3)) return false;
    counts = (static_cast<uint32_t>(bytes[2]) << 16 | static_cast<uint32_t>(bytes[1]) << 8 | bytes[0]) & 0xFFFFF;
    return true;
  }

  bool writeRegister(uint8_t which, uint8_t value) {
    start();
    const bool good = write(kAddress << 1) && write(which) && write(value);
    stop();
    return good;
  }
  bool readRegisters(uint8_t first, uint8_t* out, uint8_t count) {
    start();
    bool good = write(kAddress << 1) && write(first);
    if (good) {
      start();
      good = write(kAddress << 1 | 1);
      for (uint8_t i = 0; good && i < count; i++) out[i] = readByte(i + 1 < count);
    }
    stop();
    return good;
  }

  // ---------- Power ----------

  void on() {
    pinMode(clock_, INPUT);
    pinMode(data_, INPUT);
    digitalWrite(power_, HIGH);
    pinMode(power_, OUTPUT_H0H1);  // a strong output, because some boards have a light on them
    delay(20);
  }
  void off() {
    digitalWrite(power_, LOW);
    pinMode(power_, OUTPUT);
    // Nothing may feed the unpowered board through its data wires.
    pinMode(clock_, INPUT_PULLDOWN);
    pinMode(data_, INPUT_PULLDOWN);
    delay(5);
  }

  // ---------- I2C: a wire is pulled to 0 V, or let go ----------

  void low(uint8_t pin) {
    digitalWrite(pin, LOW);
    pinMode(pin, OUTPUT);
    delayMicroseconds(5);
  }
  void release(uint8_t pin) {
    pinMode(pin, INPUT);
    delayMicroseconds(5);
  }
  void start() {
    release(data_);
    release(clock_);
    low(data_);
    low(clock_);
  }
  void stop() {
    low(data_);
    release(clock_);
    release(data_);
  }
  bool readBit() {
    release(data_);
    release(clock_);
    const bool bit = digitalRead(data_) == HIGH;
    low(clock_);
    return bit;
  }
  void writeBit(bool bit) {
    if (bit) release(data_);
    else low(data_);
    release(clock_);
    low(clock_);
  }
  // Returns whether the chip acknowledged it.
  bool write(uint8_t byte) {
    for (int i = 7; i >= 0; i--) writeBit(byte >> i & 1);
    return !readBit();
  }
  uint8_t readByte(bool more) {
    uint8_t byte = 0;
    for (int i = 0; i < 8; i++) byte = byte << 1 | readBit();
    writeBit(!more);
    return byte;
  }

  uint8_t power_, clock_, data_;
};
constexpr Ltr390::Mode Ltr390::kUv, Ltr390::kLight;
