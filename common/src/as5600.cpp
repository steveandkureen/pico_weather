#include "wx/as5600.h"

namespace wx {

float As5600::sample() {
  uint8_t b[3];
  if (!bus_.read_reg(addr_, 0x0B, b, sizeof(b))) {
    ++errors_;
    ++fails_in_row_;
    problem_ = Problem::kNoAnswer;
    if (fails_in_row_ >= kRecoverAfter && (fails_in_row_ - kRecoverAfter) % kRecoverEvery == 0) {
      bus_.recover();
      ++recoveries_;
    }
    return -1.0f;
  }
  fails_in_row_ = 0;
  status_ = b[0];
  raw_ = static_cast<uint16_t>(((b[1] & 0x0F) << 8) | b[2]);
  if (!(status_ & kStatusMd)) {
    problem_ = Problem::kNoMagnet;
    return -1.0f;
  }
  if (status_ & kStatusMl) {
    problem_ = Problem::kTooWeak;
    return -1.0f;
  }
  problem_ = Problem::kNone;
  return static_cast<float>(raw_) * (360.0f / 4096.0f);
}

const char* As5600::problem_text() const {
  switch (problem_) {
    case Problem::kNone: return too_strong() ? "ok (magnet very close)" : "ok";
    case Problem::kNoAnswer: return "no answer on I2C";
    case Problem::kNoMagnet: return "no magnet";
    case Problem::kTooWeak: return "magnet too far";
  }
  return "?";
}

}  // namespace wx
