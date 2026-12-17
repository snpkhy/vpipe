# Provides the imported target vpipe::ffmpeg (libavformat, libavcodec, libswscale, libavutil).
#  - With vcpkg: uses the FFMPEG wrapper that vcpkg installs.
#  - Elsewhere (e.g. Linux with apt packages): uses pkg-config.

if(TARGET vpipe::ffmpeg)
    return()
endif()

find_package(FFMPEG QUIET)

add_library(vpipe::ffmpeg INTERFACE IMPORTED GLOBAL)

if(FFMPEG_FOUND)
    message(STATUS "vpipe: FFmpeg found via vcpkg")
    target_include_directories(vpipe::ffmpeg INTERFACE ${FFMPEG_INCLUDE_DIRS})
    target_link_directories(vpipe::ffmpeg INTERFACE ${FFMPEG_LIBRARY_DIRS})
    target_link_libraries(vpipe::ffmpeg INTERFACE ${FFMPEG_LIBRARIES})
else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(VPIPE_FFMPEG REQUIRED IMPORTED_TARGET
        libavformat libavcodec libswscale libavutil)
    message(STATUS "vpipe: FFmpeg found via pkg-config (avcodec ${VPIPE_FFMPEG_libavcodec_VERSION})")
    target_link_libraries(vpipe::ffmpeg INTERFACE PkgConfig::VPIPE_FFMPEG)
endif()
