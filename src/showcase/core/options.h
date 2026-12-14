#pragma once

#include <span>
#include <string>
#include <string_view>

namespace showcase::core {

/// How the application picks its windowing backend and renderer.
enum class BackendChoice {
    /// Prefer desktop OpenGL when it is available (enables the OpenGL underlay),
    /// otherwise leave the choice to Slint. Respects the SLINT_BACKEND variable.
    Auto,
    /// Leave the choice to Slint.
    Default,
    /// Require an OpenGL 3.3 renderer; the program stops when there is none.
    OpenGL,
    /// Slint's software renderer.
    Software,
    /// The custom slint::platform implementation built on GLFW.
    Glfw,
};

struct Options
{
    BackendChoice backend = BackendChoice::Auto;
    /// Index of the page to open first.
    int page = 0;
    /// Translation to select at start-up ("de", "fr"); empty keeps English.
    std::string language;
    bool show_help = false;
    /// Not empty when the command line could not be understood.
    std::string error;
};

/// Parses the arguments after the program name.
[[nodiscard]] Options parse_options(std::span<const std::string_view> arguments);

/// The text printed for --help.
[[nodiscard]] std::string usage(std::string_view program_name);

[[nodiscard]] std::string_view to_string(BackendChoice choice) noexcept;

} // namespace showcase::core
