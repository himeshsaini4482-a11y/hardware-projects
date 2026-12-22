#include "arm_protocol.h"

#include <cmath>
#include <cstdlib>
#include <cstring>

namespace arm {
namespace {

const char* trim_left(const char* begin, const char* end) {
    while (begin < end && (*begin == ' ' || *begin == '\t' || *begin == '\r' || *begin == '\n')) ++begin;
    return begin;
}
const char* trim_right(const char* begin, const char* end) {
    while (end > begin && (end[-1] == ' ' || end[-1] == '\t' || end[-1] == '\r' || end[-1] == '\n')) --end;
    return end;
}

} // namespace

ParseResult parse_command(const char* line, std::size_t length) {
    ParseResult result{ParseError::empty, {}};
    if (line == nullptr) return result;
    const char* begin = line;
    const char* end = line + length;
    begin = trim_left(begin, end);
    end = trim_right(begin, end);
    if (begin == end) return result;

    for (std::size_t index = 0; index < kChannelCount; ++index) {
        const char* comma = begin;
        while (comma < end && *comma != ',') ++comma;
        const char* token_end = trim_right(begin, comma);
        const char* token_begin = trim_left(begin, token_end);
        if (token_begin == token_end) {
            result.error = ParseError::non_numeric;
            return result;
        }
        if (token_end - token_begin >= 32) {
            result.error = ParseError::non_numeric;
            return result;
        }
        char token[32];
        const auto token_length = static_cast<std::size_t>(token_end - token_begin);
        std::memcpy(token, token_begin, token_length);
        token[token_length] = '\0';
        char* parsed_end = nullptr;
        const float value = std::strtof(token, &parsed_end);
        if (parsed_end == token || *parsed_end != '\0') {
            result.error = ParseError::non_numeric;
            return result;
        }
        if (!std::isfinite(value)) {
            result.error = ParseError::non_finite;
            return result;
        }
        if (value < kPositionMin[index] || value > kPositionMax[index]) {
            result.error = ParseError::out_of_range;
            return result;
        }
        result.positions[index] = value;
        if (index + 1 < kChannelCount) {
            if (comma == end) {
                result.error = ParseError::field_count;
                return result;
            }
            begin = comma + 1;
        } else if (comma != end) {
            result.error = ParseError::field_count;
            return result;
        }
    }
    result.error = ParseError::none;
    return result;
}

Motion::Motion(float initial_deg)
    : current_{} {
    current_.fill(initial_deg);
    target_ = current_;
}

bool Motion::advance(float max_step_deg) {
    if (!(max_step_deg > 0.0F) || !std::isfinite(max_step_deg)) return false;
    while (next_channel_ < kChannelCount && target_[next_channel_] == current_[next_channel_]) {
        ++next_channel_;
    }
    if (next_channel_ >= kChannelCount) return false;

    const std::size_t i = next_channel_;
    const float delta = target_[i] - current_[i];
    if (delta > max_step_deg) {
        current_[i] += max_step_deg;
    } else if (delta < -max_step_deg) {
        current_[i] -= max_step_deg;
    } else {
        current_[i] = target_[i];
        ++next_channel_;
    }
    return true;
}

} // namespace arm
