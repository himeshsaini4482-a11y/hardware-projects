#pragma once

#include <array>
#include <cstddef>

namespace arm {

constexpr std::size_t kChannelCount = 4;
using Positions = std::array<float, kChannelCount>;

// Command coordinates: base yaw, shoulder, elbow, gripper, in degrees.
constexpr Positions kPositionMin = {-34.0F, -45.0F, -36.0F, 0.0F};
constexpr Positions kPositionMax = { 34.0F,  45.0F,  36.0F, 40.0F};

enum class ParseError {
    none,
    empty,
    field_count,
    non_numeric,
    non_finite,
    out_of_range,
};

struct ParseResult {
    ParseError error;
    Positions positions;
    explicit operator bool() const { return error == ParseError::none; }
};

// Four CSV joint positions, in order: base, shoulder, elbow, gripper.
// Each channel is validated against its mechanical command range above.
ParseResult parse_command(const char* line, std::size_t length);

// Advances one axis at a time, by at most max_step_deg per call.
class Motion {
public:
    explicit Motion(float initial_deg = 0.0F);
    const Positions& current() const { return current_; }
    void set_target(const Positions& target) { target_ = target; next_channel_ = 0; }
    const Positions& target() const { return target_; }
    bool advance(float max_step_deg = 1.0F);
private:
    Positions current_;
    Positions target_;
    std::size_t next_channel_ = 0;
};

} // namespace arm
