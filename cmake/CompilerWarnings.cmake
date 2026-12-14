# CompilerWarnings.cmake -- not a dependency: the warning flags for the
# project's own targets, for GCC/Clang and for MSVC-style drivers (cl, clang-cl).
include_guard(GLOBAL)

option(SHOWCASE_WARNINGS_AS_ERRORS "Treat compiler warnings in the showcase sources as errors" OFF)

# showcase_enable_warnings(<target>)
function(showcase_enable_warnings target)
    # clang-cl identifies as Clang but takes MSVC command line options.
    if(MSVC OR CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
        target_compile_options(${target} PRIVATE /W4 /permissive- /utf-8)
        target_compile_definitions(${target} PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN _CRT_SECURE_NO_WARNINGS)
        if(SHOWCASE_WARNINGS_AS_ERRORS)
            target_compile_options(${target} PRIVATE /WX)
        endif()
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Wshadow -Wconversion)
        if(SHOWCASE_WARNINGS_AS_ERRORS)
            target_compile_options(${target} PRIVATE -Werror)
        endif()
    endif()
endfunction()
