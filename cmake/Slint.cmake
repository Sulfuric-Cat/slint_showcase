# Slint.cmake -- the Slint UI toolkit (https://slint.dev)
#
# Provides:   Slint::Slint, slint_target_sources()
# Strategy:   use an installed Slint (binary package or own build, found through
#             CMAKE_PREFIX_PATH) when it is new enough, otherwise build the
#             pinned release from source. The source build needs a Rust toolchain
#             (rustup, >= 1.95); Slint fetches Corrosion for that by itself.
include_guard(GLOBAL)

set(SHOWCASE_SLINT_VERSION "1.19.1" CACHE STRING "Slint release to use (also the minimum for find_package)")
set(SHOWCASE_SLINT_REPOSITORY "https://github.com/slint-ui/slint.git" CACHE STRING "Git repository Slint is fetched from")
option(SHOWCASE_SLINT_FORCE_FETCH "Always build Slint from source, ignore installed packages" OFF)

# Features of the source build that the showcase has pages for. They are only
# defaults: override any of them with -DSLINT_FEATURE_<NAME>=ON/OFF.
# (An installed package comes with whatever features it was built with; the
# application checks SLINT_ENABLED_FEATURES and hides what is missing.)
set(SLINT_FEATURE_INTERPRETER       ON CACHE BOOL "Load .slint files at run-time (Playground page)")
set(SLINT_FEATURE_BACKEND_WINIT     ON CACHE BOOL "Default windowing backend")
set(SLINT_FEATURE_RENDERER_FEMTOVG  ON CACHE BOOL "OpenGL renderer (OpenGL underlay page)")
set(SLINT_FEATURE_RENDERER_SOFTWARE ON CACHE BOOL "CPU renderer (GLFW custom platform)")
set(SLINT_FEATURE_ACCESSIBILITY     ON CACHE BOOL "Screen reader integration")
set(SLINT_FEATURE_SYSTEM_TRAY       ON CACHE BOOL "SystemTrayIcon element")
set(SLINT_FEATURE_TESTING           ON CACHE BOOL "slint::testing API (used by tests/)")
# <slint-testing.h> only declares its API when the experimental C++ APIs are on.
# (This flag does not turn on experimental language features.)
set(SLINT_FEATURE_EXPERIMENTAL      ON CACHE BOOL "Experimental C++ APIs, needed for slint::testing")

include(FetchContent)

set(_showcase_slint_find_args FIND_PACKAGE_ARGS ${SHOWCASE_SLINT_VERSION} CONFIG)
if(SHOWCASE_SLINT_FORCE_FETCH)
    set(_showcase_slint_find_args OVERRIDE_FIND_PACKAGE)
endif()

FetchContent_Declare(
    Slint
    GIT_REPOSITORY "${SHOWCASE_SLINT_REPOSITORY}"
    GIT_TAG        "v${SHOWCASE_SLINT_VERSION}"
    GIT_SHALLOW    TRUE
    SOURCE_SUBDIR  api/cpp
    SYSTEM
    ${_showcase_slint_find_args}
)
FetchContent_MakeAvailable(Slint)
unset(_showcase_slint_find_args)

if(NOT TARGET Slint::Slint)
    message(FATAL_ERROR "Slint.cmake: the Slint::Slint target is missing")
endif()

if(Slint_FOUND)
    message(STATUS "Slint: using installed package ${Slint_VERSION} (${Slint_DIR})")
else()
    message(STATUS "Slint: building v${SHOWCASE_SLINT_VERSION} from source")
endif()

# showcase_slint_has_feature(<out-var> <FEATURE_NAME>)
# Sets <out-var> to TRUE when the Slint in use was built with the feature,
# e.g. showcase_slint_has_feature(has_interp INTERPRETER).
function(showcase_slint_has_feature out_var feature)
    get_target_property(_enabled Slint::Slint SLINT_ENABLED_FEATURES)
    if(_enabled AND "${feature}" IN_LIST _enabled)
        set(${out_var} TRUE PARENT_SCOPE)
    else()
        set(${out_var} FALSE PARENT_SCOPE)
    endif()
endfunction()
