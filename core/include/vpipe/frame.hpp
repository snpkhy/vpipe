#pragma once

#include <chrono>
#include <cstdint>
#include <vector>

namespace vpipe {

using Clock = std::chrono::steady_clock;

// One decoded video frame, converted to packed RGB24.
struct Frame {
    int stream_id = 0;
    std::int64_t pts = 0;
    int width = 0;
    int height = 0;
    std::vector<std::uint8_t> rgb;  // width * height * 3 bytes
    Clock::time_point captured_at{};
};

}  // namespace vpipe
