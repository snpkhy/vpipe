include(VpipeFFmpeg)

# --- vpipe_core: the C++ library (decoding, detection, queues) ----------------------------------
add_library(vpipe_core STATIC
    src/decoder.cpp
    src/nms.cpp)

target_include_directories(vpipe_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(vpipe_core PUBLIC vpipe::ffmpeg)
target_compile_features(vpipe_core PUBLIC cxx_std_20)
set_target_properties(vpipe_core PROPERTIES POSITION_INDEPENDENT_CODE ON)
vpipe_set_warnings(vpipe_core)
vpipe_enable_sanitizers(vpipe_core)

if(VPIPE_WITH_ONNX)
    include(VpipeOnnxRuntime)
    target_sources(vpipe_core PRIVATE src/detector.cpp)
    target_link_libraries(vpipe_core PUBLIC vpipe::onnxruntime)
    target_compile_definitions(vpipe_core PUBLIC VPIPE_WITH_ONNX=1)
endif()

# --- vpipe: shared library with the C API, used by the WPF UI through P/Invoke -----------------
add_library(vpipe SHARED src/c_api.cpp)

target_include_directories(vpipe PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(vpipe PRIVATE vpipe_core)
target_compile_definitions(vpipe PRIVATE VPIPE_BUILDING_DLL VPIPE_VERSION="${PROJECT_VERSION}")
set_target_properties(vpipe PROPERTIES
    C_VISIBILITY_PRESET hidden
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON)
vpipe_set_warnings(vpipe)
vpipe_enable_sanitizers(vpipe)
