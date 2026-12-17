add_executable(vpipe-cli main.cpp)

target_link_libraries(vpipe-cli PRIVATE vpipe_core)
target_compile_definitions(vpipe-cli PRIVATE VPIPE_VERSION="${PROJECT_VERSION}")
vpipe_set_warnings(vpipe-cli)
vpipe_enable_sanitizers(vpipe-cli)

if(VPIPE_WITH_ONNX AND WIN32 AND ONNXRUNTIME_DLL)
    add_custom_command(TARGET vpipe-cli POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "${ONNXRUNTIME_DLL}" $<TARGET_FILE_DIR:vpipe-cli>)
endif()
