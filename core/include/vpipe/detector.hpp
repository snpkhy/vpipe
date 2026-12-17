#pragma once

// Built only with -DVPIPE_WITH_ONNX=ON.

#include <memory>
#include <string>
#include <vector>

#include "vpipe/detection.hpp"
#include "vpipe/frame.hpp"

namespace vpipe {

struct DetectorOptions {
    int input_size = 640;           // model input is input_size x input_size
    float score_threshold = 0.25f;
    float iou_threshold = 0.45f;
    int intra_op_threads = 0;       // 0 = let ONNX Runtime decide
};

// YOLO (v8 / 11) object detector running on ONNX Runtime.
class Detector {
public:
    explicit Detector(const std::string& model_path, DetectorOptions options = {});
    ~Detector();

    Detector(Detector&&) noexcept;
    Detector& operator=(Detector&&) noexcept;
    Detector(const Detector&) = delete;
    Detector& operator=(const Detector&) = delete;

    [[nodiscard]] std::vector<Detection> detect(const Frame& frame);

private:
    struct Impl;  // pimpl: keeps ONNX Runtime headers out of this public header
    std::unique_ptr<Impl> impl_;
};

}  // namespace vpipe
