// vpipe-cli: runs the pipeline on a file or an RTSP stream and prints throughput.

#include <chrono>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <string>
#include <string_view>

#include "vpipe/decoder.hpp"

namespace {

struct Args {
    std::string input;
    std::string model;      // used once the detector is wired in (milestone 2)
    long long max_frames = -1;  // -1 = until the end of the stream
};

void print_usage() {
    std::cout << "vpipe-cli " VPIPE_VERSION "\n\n"
                 "Usage: vpipe-cli --input <file | rtsp://...> [--model <yolo.onnx>] [--frames N]\n";
}

bool parse_args(int argc, char** argv, Args& args) {
    try {
        for (int i = 1; i < argc; ++i) {
            const std::string_view arg = argv[i];
            const auto value = [&]() -> const char* { return i + 1 < argc ? argv[++i] : nullptr; };

            if (arg == "--input") {
                const char* v = value();
                if (v == nullptr) return false;
                args.input = v;
            } else if (arg == "--model") {
                const char* v = value();
                if (v == nullptr) return false;
                args.model = v;
            } else if (arg == "--frames") {
                const char* v = value();
                if (v == nullptr) return false;
                args.max_frames = std::stoll(v);
            } else {
                if (arg != "-h" && arg != "--help") std::cerr << "Unknown argument: " << arg << '\n';
                return false;
            }
        }
    } catch (const std::exception&) {
        return false;
    }
    return !args.input.empty();
}

}  // namespace

int main(int argc, char** argv) {
    Args args;
    if (!parse_args(argc, argv, args)) {
        print_usage();
        return EXIT_FAILURE;
    }

    vpipe::Decoder decoder(args.input, /*stream_id=*/0);
    std::string error;
    if (!decoder.open(&error)) {
        std::cerr << "Cannot open " << args.input << ": " << error << '\n';
        return EXIT_FAILURE;
    }

    long long frames = 0;
    const auto start = vpipe::Clock::now();
    while (args.max_frames < 0 || frames < args.max_frames) {
        const auto frame = decoder.next();
        if (!frame) break;
        ++frames;
        // TODO(milestone 2): run the detector on *frame and measure every stage separately.
    }
    const std::chrono::duration<double> elapsed = vpipe::Clock::now() - start;

    std::cout << "Decoded " << frames << " frames in " << elapsed.count() << " s";
    if (elapsed.count() > 0.0) {
        std::cout << " (" << static_cast<double>(frames) / elapsed.count() << " FPS)";
    }
    std::cout << '\n';
    return EXIT_SUCCESS;
}
