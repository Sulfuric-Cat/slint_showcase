# Sources follow the Pitchfork layout: everything lives under src/<namespace>/,
# headers next to their sources, and is included as "showcase/...".

# --- showcase_core: logic without any UI dependency (unit-tested) ---------------

add_library(showcase_core STATIC
    showcase/core/fractal.cpp
    showcase/core/fractal.h
    showcase/core/options.cpp
    showcase/core/options.h
    showcase/core/text.cpp
    showcase/core/text.h
)
target_include_directories(showcase_core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}")
target_compile_features(showcase_core PUBLIC cxx_std_20)
set_target_properties(showcase_core PROPERTIES POSITION_INDEPENDENT_CODE ON)
showcase_enable_warnings(showcase_core)

# --- showcase_ui: the C++ generated from the .slint files -------------------------

# slint-project.json in that directory names the main file (app.slint -> app.h),
# the edition and the include paths. The generated code is split over several
# translation units so that it compiles in parallel.
add_library(showcase_ui STATIC)
target_link_libraries(showcase_ui PUBLIC Slint::Slint)
if(SHOWCASE_BUILD_TESTS)
    # slint::testing::ElementHandle finds elements by id, type and accessible
    # properties, which needs debug information in the generated code.
    # slint_target_sources() runs the compiler with the variables listed here.
    list(APPEND SLINT_COMPILER_ENV_VARS SLINT_EMIT_DEBUG_INFO=1)
endif()
slint_target_sources(showcase_ui showcase/ui
    NAMESPACE ui
    COMPILATION_UNITS 4
)
set_target_properties(showcase_ui PROPERTIES
    POSITION_INDEPENDENT_CODE ON
    # Generated code: its header is a system header for the targets using it,
    # so the project's warning flags only apply to hand-written code.
    SYSTEM ON
    # Images and fonts are compiled into the binary: the executable is self-contained.
    SLINT_EMBED_RESOURCES embed-files
    # @tr() strings come from data/translations/<lang>/LC_MESSAGES/showcase.po.
    SLINT_TRANSLATION_DOMAIN showcase
    SLINT_BUNDLE_TRANSLATIONS "${PROJECT_SOURCE_DIR}/data/translations"
)
if(MSVC OR CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
    # The generated translation units have more sections than a COFF object holds by default.
    target_compile_options(showcase_ui PRIVATE /bigobj /utf-8)
endif()

# --- showcase_app: the application and its controllers ----------------------------

add_library(showcase_app STATIC
    showcase/app/application.cpp
    showcase/app/application.h
    showcase/app/backend.cpp
    showcase/app/backend.h
    showcase/controllers/input_controller.cpp
    showcase/controllers/input_controller.h
    showcase/controllers/models_controller.cpp
    showcase/controllers/models_controller.h
    showcase/controllers/native_controller.cpp
    showcase/controllers/native_controller.h
    showcase/controllers/playground_controller.cpp
    showcase/controllers/playground_controller.h
    showcase/controllers/windows_controller.cpp
    showcase/controllers/windows_controller.h
)
target_link_libraries(showcase_app
    PUBLIC  showcase_ui showcase_core
    PRIVATE Threads::Threads
)
target_compile_definitions(showcase_app PRIVATE "SHOWCASE_BUILD_TYPE=\"$<CONFIG>\"")
# <slint.h> has no macro for this feature, so ask the Slint target.
showcase_slint_has_feature(_showcase_has_tray SYSTEM_TRAY)
if(_showcase_has_tray)
    target_compile_definitions(showcase_app PRIVATE SHOWCASE_SLINT_HAS_SYSTEM_TRAY=1)
endif()
set_target_properties(showcase_app PROPERTIES POSITION_INDEPENDENT_CODE ON)
showcase_enable_warnings(showcase_app)

if(SHOWCASE_WITH_OPENGL)
    target_sources(showcase_app PRIVATE
        showcase/gl/underlay.cpp
        showcase/gl/underlay.h
        showcase/gl/shader.cpp
        showcase/gl/shader.h
    )
    target_link_libraries(showcase_app PRIVATE showcase_glad)
    target_compile_definitions(showcase_app PUBLIC SHOWCASE_HAS_OPENGL=1)
endif()

if(SHOWCASE_WITH_GLFW)
    target_sources(showcase_app PRIVATE
        showcase/platform/glfw_platform.cpp
        showcase/platform/glfw_platform.h
        showcase/platform/gl_probe.cpp
        showcase/platform/gl_probe.h
    )
    target_link_libraries(showcase_app PRIVATE glfw)
    # glad provides the OpenGL declarations; keep GLFW from pulling in its own.
    target_compile_definitions(showcase_app
        PUBLIC  SHOWCASE_HAS_GLFW=1
        PRIVATE GLFW_INCLUDE_NONE
    )
endif()

# --- showcase: the executable ----------------------------------------------------

add_executable(showcase showcase/main.cpp)
target_link_libraries(showcase PRIVATE showcase_app)
showcase_enable_warnings(showcase)

showcase_copy_runtime_dlls(showcase)
