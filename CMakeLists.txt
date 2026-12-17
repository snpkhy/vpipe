cmake_minimum_required(VERSION 3.25)

project(vpipe
    VERSION 0.1.0
    DESCRIPTION "Real-time multi-stream video detection pipeline"
    LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Put every executable and DLL in one folder so Windows finds the DLLs at run time.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

option(VPIPE_BUILD_CLI   "Build the vpipe-cli command-line tool" ON)
option(VPIPE_BUILD_TESTS "Build the unit tests" ON)
option(VPIPE_WITH_ONNX   "Build the YOLO detector (needs ONNX Runtime, see ONNXRUNTIME_ROOT)" OFF)
option(VPIPE_SANITIZE    "Build with AddressSanitizer + UBSan (GCC/Clang)" OFF)

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
include(CompilerOptions)

add_subdirectory(core)

if(VPIPE_BUILD_CLI)
    add_subdirectory(cli)
endif()

if(VPIPE_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
