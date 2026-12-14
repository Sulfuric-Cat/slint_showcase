# Glad.cmake -- glad 2, the OpenGL function loader used by the OpenGL underlay
# page and by the GLFW platform.
#
# Provides:   showcase_glad  (static library; #include <glad/gl.h>)
# Strategy:   glad 2 is a generator: its CMake module runs a Python script at
#             build time to produce a loader for exactly the API requested
#             below. That needs Python 3 with the jinja2 package.
include_guard(GLOBAL)

set(SHOWCASE_GLAD_VERSION "v2.0.8" CACHE STRING "glad 2 release to fetch")
# Desktop OpenGL 3.3 core profile: available everywhere Slint's OpenGL
# renderers run on desktop, and enough for the shaders in src/showcase/gl.
set(SHOWCASE_GLAD_API "gl:core=3.3" CACHE STRING "API specification handed to the glad generator")

find_package(Python COMPONENTS Interpreter QUIET)
if(NOT Python_Interpreter_FOUND)
    message(FATAL_ERROR
        "Glad.cmake: glad 2 generates its loader with Python, but no Python 3 interpreter was found.\n"
        "Install Python 3 and the jinja2 package, or configure with -DSHOWCASE_WITH_OPENGL=OFF.")
endif()
execute_process(
    COMMAND "${Python_EXECUTABLE}" -c "import jinja2"
    RESULT_VARIABLE _showcase_jinja2_missing
    OUTPUT_QUIET ERROR_QUIET
)
if(_showcase_jinja2_missing)
    message(FATAL_ERROR
        "Glad.cmake: the Python package 'jinja2' is missing for ${Python_EXECUTABLE}.\n"
        "Install it with:  \"${Python_EXECUTABLE}\" -m pip install jinja2\n"
        "or configure with -DSHOWCASE_WITH_OPENGL=OFF.")
endif()
unset(_showcase_jinja2_missing)

include(FetchContent)
FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad.git
    GIT_TAG        "${SHOWCASE_GLAD_VERSION}"
    GIT_SHALLOW    TRUE
    SOURCE_SUBDIR  cmake
    SYSTEM
)
FetchContent_MakeAvailable(glad)

# LOADER adds gladLoaderLoadGL(), which finds the system's OpenGL library by
# itself: Slint's rendering notifier hands C++ a current context but no
# "get proc address" function. REPRODUCIBLE keeps the generator offline by
# using the specification files shipped with glad.
#
# glad_add_library() builds a shared library whenever BUILD_SHARED_LIBS is on,
# even when STATIC is asked for, and Slint turns that variable on.
set(_showcase_saved_shared_libs "${BUILD_SHARED_LIBS}")
set(BUILD_SHARED_LIBS OFF)
glad_add_library(showcase_glad STATIC REPRODUCIBLE LOADER API ${SHOWCASE_GLAD_API})
set(BUILD_SHARED_LIBS "${_showcase_saved_shared_libs}")
unset(_showcase_saved_shared_libs)
# The generated loader is third-party code: no warnings from its headers.
set_target_properties(showcase_glad PROPERTIES POSITION_INDEPENDENT_CODE ON SYSTEM ON)

message(STATUS "glad: generating a loader for '${SHOWCASE_GLAD_API}' (${SHOWCASE_GLAD_VERSION})")
