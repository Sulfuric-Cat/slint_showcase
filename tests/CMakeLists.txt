# Tests are registered with CTest: `ctest --test-dir <build>`.
# PRE_TEST discovery lists the test cases when ctest runs instead of at build
# time, so building never has to start an executable.

# --- Unit tests of the UI-independent logic --------------------------------------

add_executable(showcase_core_tests
    core/fractal_test.cpp
    core/options_test.cpp
    core/text_test.cpp
)
target_link_libraries(showcase_core_tests PRIVATE showcase_core Catch2::Catch2WithMain)
showcase_enable_warnings(showcase_core_tests)
catch_discover_tests(showcase_core_tests DISCOVERY_MODE PRE_TEST)

# --- UI tests on Slint's headless testing backend ---------------------------------

# slint::testing needs both features of the Slint build.
showcase_slint_has_feature(_showcase_has_testing TESTING)
showcase_slint_has_feature(_showcase_has_experimental EXPERIMENTAL)
if(_showcase_has_testing AND _showcase_has_experimental)
    add_executable(showcase_ui_tests
        ui/main.cpp
        ui/controllers_test.cpp
        ui/navigation_test.cpp
    )
    target_link_libraries(showcase_ui_tests PRIVATE showcase_app Catch2::Catch2)
    showcase_enable_warnings(showcase_ui_tests)
    showcase_copy_runtime_dlls(showcase_ui_tests)
    catch_discover_tests(showcase_ui_tests DISCOVERY_MODE PRE_TEST)
else()
    message(STATUS "Tests: this Slint lacks SLINT_FEATURE_TESTING or SLINT_FEATURE_EXPERIMENTAL; skipping the UI tests")
endif()
