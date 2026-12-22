#pragma once
#include <stdint.h>

// Pure control-logic prototype. Inputs must be calibrated so larger means
// darker (0..1000). This code does not configure pins or enable motors.
namespace line_robot {
struct Command { int16_t left; int16_t right; bool armed; };
class Controller {
 public:
  Controller() : armed_(false), last_request_(false) {}
  Command update(const uint16_t* dark, bool calibrated, bool sample_fresh,
                 bool hardware_ok, bool request_arm) {
    const bool rising = request_arm && !last_request_;
    last_request_ = request_arm;
    if (!dark || !calibrated || !sample_fresh || !hardware_ok) {
      armed_ = false;
      return stopped();
    }
    int32_t sum = 0;
    int32_t weighted = 0;
    const int16_t pos[4] = {-1500, -500, 500, 1500};
    for (uint8_t i = 0; i < 4; ++i) {
      if (dark[i] > 1000) { armed_ = false; return stopped(); }
      sum += dark[i];
      weighted += static_cast<int32_t>(dark[i]) * pos[i];
    }
    // Exploratory threshold only: final hardware needs calibration and tests.
    if (sum < 500) { armed_ = false; return stopped(); }
    if (rising) armed_ = true;
    if (!armed_) return stopped();
    const int32_t error = weighted / sum;
    const int32_t turn = error * 400 / 1500;
    return Command{clamp(600 + turn), clamp(600 - turn), true};
  }
 private:
  static int16_t clamp(int32_t x) {
    if (x < 0) return 0;
    if (x > 1000) return 1000;
    return static_cast<int16_t>(x);
  }
  static Command stopped() { return Command{0, 0, false}; }
  bool armed_;
  bool last_request_;
};
}
