/*
 * vpipe C API.
 *
 * A plain C interface on top of the C++ core, so other languages (the WPF UI via P/Invoke,
 * Python via ctypes, ...) can drive the pipeline. Rules at this boundary:
 *   - no C++ exceptions cross it: every call returns a vpipe_status;
 *   - memory allocated by vpipe is released by vpipe (vpipe_destroy);
 *   - callers own the buffers they pass in (vpipe_get_frame copies into dst).
 */
#ifndef VPIPE_VPIPE_H
#define VPIPE_VPIPE_H

#include <stdint.h>

#if defined(_WIN32)
#  if defined(VPIPE_BUILDING_DLL)
#    define VPIPE_API __declspec(dllexport)
#  else
#    define VPIPE_API __declspec(dllimport)
#  endif
#else
#  define VPIPE_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef enum vpipe_status {
    VPIPE_OK = 0,
    VPIPE_ERR_INVALID_ARGUMENT = 1,
    VPIPE_ERR_NOT_IMPLEMENTED = 2,
    VPIPE_ERR_IO = 3,
    VPIPE_ERR_BUFFER_TOO_SMALL = 4,
    VPIPE_ERR_INTERNAL = 5
} vpipe_status;

typedef struct vpipe_pipeline vpipe_pipeline;

typedef struct vpipe_stats {
    double fps;
    double latency_p50_ms;
    double latency_p95_ms;
    uint64_t frames_processed;
    uint64_t frames_dropped;
} vpipe_stats;

VPIPE_API const char* vpipe_version(void);

/* config_json may be NULL for defaults. */
VPIPE_API vpipe_status vpipe_create(const char* config_json, vpipe_pipeline** out);
VPIPE_API vpipe_status vpipe_add_stream(vpipe_pipeline* pipeline, const char* url, int32_t* out_stream_id);
VPIPE_API vpipe_status vpipe_start(vpipe_pipeline* pipeline);

/* Copies the latest annotated RGB24 frame of a stream into dst (width * height * 3 bytes). */
VPIPE_API vpipe_status vpipe_get_frame(vpipe_pipeline* pipeline, int32_t stream_id,
                                       uint8_t* dst, int32_t dst_size,
                                       int32_t* out_width, int32_t* out_height);

VPIPE_API vpipe_status vpipe_get_stats(vpipe_pipeline* pipeline, vpipe_stats* out);
VPIPE_API void vpipe_stop(vpipe_pipeline* pipeline);
VPIPE_API void vpipe_destroy(vpipe_pipeline* pipeline);

#ifdef __cplusplus
}
#endif

#endif /* VPIPE_VPIPE_H */
