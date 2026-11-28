// ams AS5600 magnetic angle sensor (the wind vane), read over I2C.
//
// One 3-byte read per sample: STATUS (0x0B) then RAW ANGLE (0x0C-0x0D).
// RAW ANGLE ignores the chip's one-time-programmable zero/max settings, so a
// board someone has programmed still reads 0..4095 = 0..360°. North is set in
// the base station's settings (vane offset), not in the chip.
//
// A sample is only trusted when the chip says it sees a magnet that isn't
// too weak (MD set, ML clear). "Too strong" (MH) still gives good angles and
// is reported, not rejected.
//
// Failures: each failed read counts; after a few in a row the bus is
// recovered (clock out a stuck slave), at most once every kRecoverEvery
// failures so a missing sensor doesn't keep the bus busy.
#pragma once

#include <cstdint>

#include "wx/i2c_bus.h"

namespace wx {

class As5600 {
 public:
  static constexpr uint8_t kAddr = 0x36;
  static constexpr uint8_t kStatusMd = 0x20;  // magnet detected
  static constexpr uint8_t kStatusMl = 0x10;  // magnet too weak
  static constexpr uint8_t kStatusMh = 0x08;  // magnet too strong

  explicit As5600(I2cBus& bus, uint8_t addr = kAddr) : bus_(bus), addr_(addr) {}

  // One reading. Returns the angle in degrees [0, 360), or -1 when there is
  // no trustworthy angle (no answer, no magnet, magnet too weak).
  float sample();

  enum class Problem : uint8_t { kNone, kNoAnswer, kNoMagnet, kTooWeak };
  Problem problem() const { return problem_; }
  const char* problem_text() const;
  uint8_t status() const { return status_; }      // last STATUS byte read
  uint16_t raw_angle() const { return raw_; }     // last RAW ANGLE, 0..4095
  bool too_strong() const { return (status_ & kStatusMh) != 0; }
  uint32_t errors() const { return errors_; }     // failed I2C reads, total
  uint32_t recoveries() const { return recoveries_; }

  static constexpr int kRecoverAfter = 3;
  static constexpr int kRecoverEvery = 30;

 private:
  I2cBus& bus_;
  uint8_t addr_;
  Problem problem_ = Problem::kNoAnswer;
  uint8_t status_ = 0;
  uint16_t raw_ = 0;
  uint32_t errors_ = 0;
  uint32_t recoveries_ = 0;
  int fails_in_row_ = 0;
};

}  // namespace wx
