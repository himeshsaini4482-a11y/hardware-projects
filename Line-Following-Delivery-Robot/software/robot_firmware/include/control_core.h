#pragma once
#include <cmath>

struct WheelTargets { float left_mps; float right_mps; };

inline float clampFloat(float value, float low, float high) {
  return value < low ? low : (value > high ? high : value);
}

// curvature is signed inverse radius in 1/m; positive curvature is a left turn.
inline WheelTargets pathToWheelTargets(float requested_mps, float curvature_1pm,
                                      float track_m, float max_speed_mps,
                                      float max_lat_accel_mps2) {
  float v = clampFloat(requested_mps, 0.0f, max_speed_mps);
  const float k = std::fabs(curvature_1pm);
  if (k > 1.0e-6f) {
    const float lateral_cap = std::sqrt(max_lat_accel_mps2 / k);
    if (lateral_cap < v) v = lateral_cap;
  }
  const float half_track = 0.5f * track_m;
  WheelTargets out{v * (1.0f - curvature_1pm * half_track),
                   v * (1.0f + curvature_1pm * half_track)};
  const float peak = std::fmax(std::fabs(out.left_mps), std::fabs(out.right_mps));
  if (peak > max_speed_mps && peak > 0.0f) {
    const float scale = max_speed_mps / peak;
    out.left_mps *= scale;
    out.right_mps *= scale;
  }
  return out;
}

inline float slewSpeed(float current_mps, float target_mps, float accel_mps2,
                       float decel_mps2, float dt_s) {
  const bool decelerating = (std::fabs(target_mps) < std::fabs(current_mps)) ||
                            (current_mps * target_mps < 0.0f);
  const float step = (decelerating ? decel_mps2 : accel_mps2) * dt_s;
  const float delta = target_mps - current_mps;
  if (delta > step) return current_mps + step;
  if (delta < -step) return current_mps - step;
  return target_mps;
}

inline bool mayDrive(bool safety_ok, bool armed, bool command_fresh) {
  return safety_ok && armed && command_fresh;
}
