#include "vpipe/nms.hpp"

namespace vpipe {

float iou([[maybe_unused]] const Box& a, [[maybe_unused]] const Box& b) noexcept {
    // TODO(milestone 2): area of the intersection / area of the union.
    //  Guard against zero-area boxes (return 0, never divide by zero).
    return 0.f;
}

std::vector<Detection> nms(std::vector<Detection> detections, [[maybe_unused]] float iou_threshold) {
    // TODO(milestone 2):
    //  1. sort by score, descending;
    //  2. walk the list, keep a box, suppress later boxes of the same class with iou > threshold.
    //  Start with the simple O(n^2) version, measure it, optimise later if it shows up in profiles.
    //  Tests: tests/test_nms.cpp (remove the DISABLED_ prefix when done).
    return detections;
}

}  // namespace vpipe
