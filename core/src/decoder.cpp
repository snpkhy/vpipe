#include "vpipe/decoder.hpp"

#include <utility>

namespace vpipe {

Decoder::Decoder(std::string url, int stream_id, DecoderOptions options)
    : url_(std::move(url)), stream_id_(stream_id), options_(options) {}

bool Decoder::open(std::string* error) {
    // TODO(milestone 1): open the source and set up the decoder.
    //  1. Build an AVDictionary with demuxer options:
    //       "rtsp_transport" = "tcp"                       if options_.rtsp_over_tcp
    //       "fflags" = "nobuffer", "flags" = "low_delay"   if options_.low_latency
    //  2. avformat_open_input(...) and store the result in format_.
    //     (avformat_open_input frees the context itself on failure.) Free the dictionary afterwards.
    //  3. avformat_find_stream_info(format_.get(), nullptr).
    //  4. av_find_best_stream(..., AVMEDIA_TYPE_VIDEO, ...) -> video_stream_index_ and the AVCodec.
    //  5. avcodec_alloc_context3 -> codec_, avcodec_parameters_to_context, avcodec_open2.
    //  6. Allocate packet_ and frame_ once (ff::make_packet / ff::make_frame) and reuse them.
    //  Report every failure through `error` using ff::error_string(ret).
    if (error != nullptr) {
        *error = "Decoder::open is not implemented yet (see core/src/decoder.cpp)";
    }
    return false;
}

std::optional<Frame> Decoder::next() {
    // TODO(milestone 1): read and decode the next video frame.
    //  - loop: av_read_frame -> skip packets of other streams -> avcodec_send_packet
    //          -> avcodec_receive_frame (AVERROR(EAGAIN): read more; AVERROR_EOF: end of stream)
    //  - av_packet_unref after every packet.
    //  - sws_getCachedContext + sws_scale: source pixel format -> AV_PIX_FMT_RGB24
    //    (resize to options_.output_width/height if they are set) straight into Frame::rgb.
    //  - fill stream_id_, pts, width, height and captured_at = Clock::now().
    return std::nullopt;
}

}  // namespace vpipe
