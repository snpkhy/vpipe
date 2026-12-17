# vpipe

Real-time multi-stream video detection pipeline in modern C++.

vpipe decodes several video streams at once (files or RTSP cameras) with **FFmpeg**, runs **YOLO**
object detection on **ONNX Runtime**, and measures latency and throughput at every stage.
The core is plain C++20 with a small C API, so a desktop UI (a WPF app, developed in a separate
repository) or any other language can drive it through P/Invoke / FFI.

> Status: early work in progress. See the roadmap below.

## Architecture

```
 [camera 1..N] --> capture + decode (FFmpeg, one thread per stream)
                    --> bounded queue (drop-oldest, keeps latency low)
                    --> preprocess (letterbox, HWC -> CHW)
                    --> inference (ONNX Runtime, worker pool / batching)
                    --> postprocess (decode boxes, NMS)
                    --> output (annotated frames, JSON events)
                    + per-stage metrics (FPS, p50 / p95 latency, dropped frames)

 core (C++20)  ->  vpipe.dll / libvpipe.so (C API)  ->  UI apps (separate repos, P/Invoke / FFI)
               ->  vpipe-cli
```

## Roadmap

- [ ] **M1. Decoding**: FFmpeg demux + decode of a file / RTSP stream into RGB frames (`Decoder`)
- [ ] **M2. Detection**: YOLO on ONNX Runtime, letterbox, output parsing, own NMS (`Detector`, `nms`)
- [ ] **M3. Metrics**: per-stage timers, p50 / p95 latency, FPS; first benchmark table
- [ ] **M4. Multi-stream**: thread per stream, `BoundedQueue`, inference worker pool / batching
- [ ] **M5. Optimisation**: zero-copy where possible, buffer reuse, int8 model, hardware decoding
      (D3D11VA / NVDEC), profiling with Tracy / perf
- [ ] **M6. C API**: stream control, latest annotated frame and stats for external UIs
- [ ] **M7. Quality**: ThreadSanitizer build, more tests, benchmark automation

## Building

### Windows (MSVC + vcpkg)

Requirements: Visual Studio or *Build Tools for Visual Studio* (2022 or newer) with
*Desktop development with C++*, CMake 3.25+, [vcpkg](https://github.com/microsoft/vcpkg) with `VCPKG_ROOT` set.
The preset uses the newest installed Visual Studio generator.

```powershell
cmake --preset windows             # vcpkg installs FFmpeg and GoogleTest (first run takes a while)
cmake --build --preset windows-debug
ctest --preset windows-debug
```

### Linux

```bash
sudo apt-get install -y cmake ninja-build pkg-config \
    libavformat-dev libavcodec-dev libswscale-dev libavutil-dev libgtest-dev
cmake --preset linux-debug          # or linux-asan for AddressSanitizer + UBSan
cmake --build --preset linux-debug
ctest --preset linux-debug
```

### Detector (ONNX Runtime)

The detector is optional until milestone 2. Download a release from
[microsoft/onnxruntime](https://github.com/microsoft/onnxruntime/releases), unpack it and configure with:

```
-DVPIPE_WITH_ONNX=ON -DONNXRUNTIME_ROOT=<unpacked folder>
```

Export a model with `scripts/export_model.ps1` (needs Python; writes `models/yolo11n.onnx`).

## Running

```powershell
vpipe-cli --input video.mp4 --frames 500
vpipe-cli --input rtsp://localhost:8554/cam1
```

To simulate several cameras locally, run [mediamtx](https://github.com/bluenviron/mediamtx) and
`scripts/fake_cameras.ps1 -Video video.mp4 -Count 4`.

## Project layout

```
core/       C++ library: decoder, detector, queues, C API (vpipe.h)
cli/        vpipe-cli command-line tool
tests/      GoogleTest unit tests
bench/      benchmark scripts and results
models/     ONNX models (not committed)
scripts/    model export, fake RTSP cameras
```

## Benchmarks

Coming with milestone 3.

| Streams | Resolution | Model | FPS / stream | p50 latency | p95 latency | CPU |
|--------:|-----------:|-------|-------------:|------------:|------------:|----:|
|       – |          – | –     |            – |           – |           – |   – |
