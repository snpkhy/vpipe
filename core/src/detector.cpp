#include "vpipe/detector.hpp"

#include <onnxruntime_cxx_api.h>

#include "vpipe/nms.hpp"

namespace vpipe {

struct Detector::Impl {
    Ort::Env env{ORT_LOGGING_LEVEL_WARNING, "vpipe"};
    Ort::SessionOptions session_options;
    std::unique_ptr<Ort::Session> session;
    DetectorOptions options;
};

Detector::Detector(const std::string& model_path, DetectorOptions options)
    : impl_(std::make_unique<Impl>()) {
    impl_->options = options;
    impl_->session_options.SetIntraOpNumThreads(options.intra_op_threads);
    impl_->session_options.SetGraphOptimizationLevel(GraphOptimizationLevel::ORT_ENABLE_ALL);

    // ORTCHAR_T is wchar_t on Windows and char elsewhere. This conversion is fine for ASCII paths.
    const std::basic_string<ORTCHAR_T> path(model_path.begin(), model_path.end());
    impl_->session = std::make_unique<Ort::Session>(impl_->env, path.c_str(), impl_->session_options);
}

Detector::~Detector() = default;
Detector::Detector(Detector&&) noexcept = default;
Detector& Detector::operator=(Detector&&) noexcept = default;

std::vector<Detection> Detector::detect([[maybe_unused]] const Frame& frame) {
    // TODO(milestone 2):
    //  1. Letterbox frame.rgb to input_size x input_size (keep aspect ratio, pad with 114),
    //     remember scale and padding to map boxes back to the original frame.
    //  2. HWC uint8 -> CHW float in [0, 1], into a buffer you allocate once and reuse.
    //  3. Ort::Value::CreateTensor over that buffer, session->Run(...).
    //  4. Output is [1, 84, N]: 4 box values (cx, cy, w, h) + 80 class scores per candidate.
    //     Keep candidates above score_threshold, convert to x1/y1/x2/y2 in frame coordinates.
    //  5. return nms(candidates, impl_->options.iou_threshold);
    return {};
}

}  // namespace vpipe
