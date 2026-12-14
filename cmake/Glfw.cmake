# Glfw.cmake -- GLFW, the windowing library behind the custom Slint platform
# (src/showcase/platform/glfw_platform.cpp) and the OpenGL capability probe.
#
# Provides:   glfw
# Strategy:   use an installed GLFW (>= 3.4) when there is one, otherwise build
#             the pinned release from source as a static library.
#             On Linux the source build needs the X11 and/or Wayland development
#             packages (see README.md).
include_guard(GLOBAL)

set(SHOWCASE_GLFW_VERSION "3.5.1" CACHE STRING "GLFW release to fetch when no installed GLFW is found")

# Only the library: no docs, tests, examples or install rules of GLFW itself.
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_INSTALL        OFF CACHE BOOL "" FORCE)

include(FetchContent)
FetchContent_Declare(
    glfw3
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        "${SHOWCASE_GLFW_VERSION}"
    GIT_SHALLOW    TRUE
    SYSTEM
    FIND_PACKAGE_ARGS 3.4 CONFIG
)

# GLFW is linked statically into the application, whatever BUILD_SHARED_LIBS
# says for the rest of the build (Slint, for example, defaults to shared).
set(_showcase_saved_shared_libs "${BUILD_SHARED_LIBS}")
set(BUILD_SHARED_LIBS OFF)
FetchContent_MakeAvailable(glfw3)
set(BUILD_SHARED_LIBS "${_showcase_saved_shared_libs}")
unset(_showcase_saved_shared_libs)

if(NOT TARGET glfw)
    message(FATAL_ERROR "Glfw.cmake: the glfw target is missing")
endif()

if(glfw3_FOUND)
    message(STATUS "GLFW: using installed package ${glfw3_VERSION}")
else()
    message(STATUS "GLFW: building ${SHOWCASE_GLFW_VERSION} from source")
endif()
