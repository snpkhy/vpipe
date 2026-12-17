# Provides the imported target vpipe::onnxruntime from a prebuilt ONNX Runtime package.
# Download a release from https://github.com/microsoft/onnxruntime/releases, unpack it and pass
#   -DONNXRUNTIME_ROOT=<path to the unpacked folder>  (it contains include/ and lib/)

if(TARGET vpipe::onnxruntime)
    return()
endif()

set(ONNXRUNTIME_ROOT "" CACHE PATH "Folder of the unpacked ONNX Runtime release")

find_path(ONNXRUNTIME_INCLUDE_DIR onnxruntime_cxx_api.h
    HINTS ${ONNXRUNTIME_ROOT}/include ${ONNXRUNTIME_ROOT}/include/onnxruntime/core/session)
find_library(ONNXRUNTIME_LIBRARY onnxruntime HINTS ${ONNXRUNTIME_ROOT}/lib)

if(NOT ONNXRUNTIME_INCLUDE_DIR OR NOT ONNXRUNTIME_LIBRARY)
    message(FATAL_ERROR
        "VPIPE_WITH_ONNX is ON but ONNX Runtime was not found. Set ONNXRUNTIME_ROOT to the unpacked release.")
endif()

add_library(vpipe::onnxruntime INTERFACE IMPORTED GLOBAL)
target_include_directories(vpipe::onnxruntime INTERFACE ${ONNXRUNTIME_INCLUDE_DIR})
target_link_libraries(vpipe::onnxruntime INTERFACE ${ONNXRUNTIME_LIBRARY})

# On Windows the DLL has to sit next to the executable; cli/ copies it after the build.
if(WIN32)
    find_file(ONNXRUNTIME_DLL onnxruntime.dll HINTS ${ONNXRUNTIME_ROOT}/lib)
    set(ONNXRUNTIME_DLL ${ONNXRUNTIME_DLL} CACHE INTERNAL "")
endif()

message(STATUS "vpipe: ONNX Runtime found at ${ONNXRUNTIME_ROOT}")
