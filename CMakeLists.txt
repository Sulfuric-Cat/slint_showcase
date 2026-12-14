# 3.25: FetchContent_Declare(SYSTEM) and the SYSTEM target property.
cmake_minimum_required(VERSION 3.25)

project(slint-showcase
    VERSION 0.1.0
    DESCRIPTION "A tour of the Slint UI toolkit in C++"
    LANGUAGES C CXX
)

# --- Project-wide settings ------------------------------------------------------

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# Executables and the DLLs they need end up side by side (matters on Windows).
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")

option(SHOWCASE_WITH_OPENGL "Build the OpenGL underlay page (needs glad 2)" ON)
option(SHOWCASE_WITH_GLFW "Build the GLFW custom platform (needs GLFW and glad 2)" ON)
option(SHOWCASE_BUILD_TESTS "Build the tests in tests/ (needs Catch2)" ${PROJECT_IS_TOP_LEVEL})

if(SHOWCASE_WITH_GLFW AND NOT SHOWCASE_WITH_OPENGL)
    message(FATAL_ERROR "SHOWCASE_WITH_GLFW needs SHOWCASE_WITH_OPENGL: the GLFW platform presents its frames with OpenGL.")
endif()

# --- Dependencies: one file per dependency in cmake/ -----------------------------

list(PREPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

include(CompilerWarnings)
include(RuntimeDlls)
include(Threads)
include(Slint)
if(SHOWCASE_WITH_OPENGL)
    include(Glad)
endif()
if(SHOWCASE_WITH_GLFW)
    include(Glfw)
endif()

# --- Targets --------------------------------------------------------------------

add_subdirectory(src)

if(SHOWCASE_BUILD_TESTS)
    include(Catch2)
    enable_testing()
    add_subdirectory(tests)
endif()
