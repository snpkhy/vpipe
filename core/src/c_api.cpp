#include "vpipe/vpipe.h"

#include <exception>

// TODO(milestone 4): own the decoders, queues, worker threads and stats here.
struct vpipe_pipeline {};

namespace {

// Runs `fn` and turns any C++ exception into a status code: exceptions must never cross the C ABI.
template <typename Fn>
vpipe_status guarded(Fn&& fn) noexcept {
    try {
        return fn();
    } catch (...) {
        return VPIPE_ERR_INTERNAL;
    }
}

}  // namespace

extern "C" {

const char* vpipe_version(void) { return VPIPE_VERSION; }

vpipe_status vpipe_create(const char* config_json, vpipe_pipeline** out) {
    if (out == nullptr) {
        return VPIPE_ERR_INVALID_ARGUMENT;
    }
    (void)config_json;  // TODO: parse the configuration
    return guarded([&] {
        *out = new vpipe_pipeline{};
        return VPIPE_OK;
    });
}

vpipe_status vpipe_add_stream(vpipe_pipeline* pipeline, const char* url, int32_t* out_stream_id) {
    if (pipeline == nullptr || url == nullptr || out_stream_id == nullptr) {
        return VPIPE_ERR_INVALID_ARGUMENT;
    }
    return VPIPE_ERR_NOT_IMPLEMENTED;
}

vpipe_status vpipe_start(vpipe_pipeline* pipeline) {
    if (pipeline == nullptr) {
        return VPIPE_ERR_INVALID_ARGUMENT;
    }
    return VPIPE_ERR_NOT_IMPLEMENTED;
}

vpipe_status vpipe_get_frame(vpipe_pipeline* pipeline, int32_t stream_id, uint8_t* dst, int32_t dst_size,
                             int32_t* out_width, int32_t* out_height) {
    if (pipeline == nullptr || dst == nullptr || dst_size <= 0 || out_width == nullptr ||
        out_height == nullptr || stream_id < 0) {
        return VPIPE_ERR_INVALID_ARGUMENT;
    }
    return VPIPE_ERR_NOT_IMPLEMENTED;
}

vpipe_status vpipe_get_stats(vpipe_pipeline* pipeline, vpipe_stats* out) {
    if (pipeline == nullptr || out == nullptr) {
        return VPIPE_ERR_INVALID_ARGUMENT;
    }
    *out = vpipe_stats{};
    return VPIPE_ERR_NOT_IMPLEMENTED;
}

void vpipe_stop(vpipe_pipeline* pipeline) {
    (void)pipeline;  // TODO: stop worker threads
}

void vpipe_destroy(vpipe_pipeline* pipeline) { delete pipeline; }

}  // extern "C"
