# Shared compiler settings for vpipe targets.

function(vpipe_set_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8)
    else()
        target_compile_options(${target} PRIVATE
            -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion)
    endif()
endfunction()

# AddressSanitizer + UndefinedBehaviorSanitizer (GCC/Clang only).
# For data races, configure a separate build with -fsanitize=thread instead.
function(vpipe_enable_sanitizers target)
    if(NOT VPIPE_SANITIZE OR MSVC)
        return()
    endif()
    target_compile_options(${target} PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
    target_link_options(${target} PRIVATE -fsanitize=address,undefined)
endfunction()
