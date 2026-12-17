#pragma once

#include <optional>
#include <string>

#include "vpipe/ffmpeg_raii.hpp"
#include "vpipe/frame.hpp"

namespace vpipe {

struct DecoderOptions {
    bool rtsp_over_tcp = true;  // TCP avoids packet loss artefacts on RTSP
    bool low_latency = true;    // fflags=nobuffer, flags=low_delay
    int output_width = 0;       // 0 = keep the source size
    int output_height = 0;
};

// Reads one video source (file or rtsp://...) and returns decoded RGB24 frames.
// Not thread-safe: use one Decoder per stream and per thread.
class Decoder {
public:
    Decoder(std::string url, int stream_id, DecoderOptions options = {});

    Decoder(const Decoder&) = delete;
    Decoder& operator=(const Decoder&) = delete;
    Decoder(Decoder&&) noexcept = default;
    Decoder& operator=(Decoder&&) noexcept = default;
    ~Decoder() = default;

    // Opens the source and the decoder. On failure returns false and fills `error` if given.
    [[nodiscard]] bool open(std::string* error = nullptr);

    // Next decoded frame, or std::nullopt at end of stream / on error.
    [[nodiscard]] std::optional<Frame> next();

    [[nodiscard]] bool is_open() const noexcept { return codec_ != nullptr; }
    [[nodiscard]] const std::string& url() const noexcept { return url_; }

private:
    std::string url_;
    int stream_id_ = 0;
    DecoderOptions options_;

    ff::FormatContextPtr format_;
    ff::CodecContextPtr codec_;
    ff::PacketPtr packet_;
    ff::FramePtr frame_;
    ff::SwsContextPtr sws_;
    int video_stream_index_ = -1;
};

}  // namespace vpipe
