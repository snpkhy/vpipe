#pragma once

#include <vector>

#include "vpipe/detection.hpp"

namespace vpipe {

// Intersection over union of two boxes, in [0, 1].
[[nodiscard]] float iou(const Box& a, const Box& b) noexcept;

// Class-aware non-maximum suppression: keeps the highest-scoring box and removes boxes of the
// same class that overlap it by more than `iou_threshold`. Result is sorted by score, descending.
[[nodiscard]] std::vector<Detection> nms(std::vector<Detection> detections, float iou_threshold);

}  // namespace vpipe
