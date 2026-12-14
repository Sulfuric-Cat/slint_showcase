# Catch2.cmake -- the test framework used by tests/. Only included when
# SHOWCASE_BUILD_TESTS is ON.
#
# Provides:   Catch2::Catch2WithMain, catch_discover_tests()
# Strategy:   use an installed Catch2 v3 when there is one, otherwise build the
#             pinned release from source.
include_guard(GLOBAL)

set(SHOWCASE_CATCH2_VERSION "v3.16.1" CACHE STRING "Catch2 release to fetch when no installed Catch2 is found")

include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        "${SHOWCASE_CATCH2_VERSION}"
    GIT_SHALLOW    TRUE
    SYSTEM
    FIND_PACKAGE_ARGS 3 CONFIG
)

# Like GLFW, Catch2 is linked statically into the test executables.
set(_showcase_saved_shared_libs "${BUILD_SHARED_LIBS}")
set(BUILD_SHARED_LIBS OFF)
FetchContent_MakeAvailable(Catch2)
set(BUILD_SHARED_LIBS "${_showcase_saved_shared_libs}")
unset(_showcase_saved_shared_libs)

# The fetched source tree keeps the CTest integration under extras/; an
# installed package already has it on the module path.
if(NOT Catch2_FOUND)
    list(APPEND CMAKE_MODULE_PATH "${catch2_SOURCE_DIR}/extras")
endif()
include(Catch)
