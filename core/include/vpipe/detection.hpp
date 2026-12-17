#pragma once

namespace vpipe {

// Axis-aligned box in pixel coordinates of the original frame.
struct Box {
    float x1 = 0.f;
    float y1 = 0.f;
    float x2 = 0.f;
    float y2 = 0.f;
};

struct Detection {
    Box box{};
    float score = 0.f;
    int class_id = -1;
};

}  // namespace vpipe
