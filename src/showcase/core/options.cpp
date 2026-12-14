#include "showcase/core/options.h"

#include "showcase/core/text.h"

#include <cmath>
#include <optional>

namespace showcase::core {

namespace {

std::optional<BackendChoice> parse_backend(std::string_view value)
{
    const std::string name = to_lower_ascii(value);
    if (name == "auto")
        return BackendChoice::Auto;
    if (name == "default")
        return BackendChoice::Default;
    if (name == "opengl" || name == "gl")
        return BackendChoice::OpenGL;
    if (name == "software" || name == "sw")
        return BackendChoice::Software;
    if (name == "glfw")
        return BackendChoice::Glfw;
    return std::nullopt;
}

} // namespace

Options parse_options(std::span<const std::string_view> arguments)
{
    Options options;

    for (std::size_t i = 0; i < arguments.size(); ++i) {
        std::string_view argument = arguments[i];

        if (argument == "-h" || argument == "--help") {
            options.show_help = true;
            continue;
        }

        // Accept both "--name value" and "--name=value".
        std::optional<std::string_view> inline_value;
        if (const auto equals = argument.find('='); equals != std::string_view::npos && argument.starts_with("--")) {
            inline_value = argument.substr(equals + 1);
            argument = argument.substr(0, equals);
        }

        const auto value = [&]() -> std::optional<std::string_view> {
            if (inline_value)
                return inline_value;
            if (i + 1 < arguments.size())
                return arguments[++i];
            return std::nullopt;
        };

        if (argument == "--backend") {
            const auto text = value();
            const auto backend = text ? parse_backend(*text) : std::nullopt;
            if (!backend) {
                options.error = "--backend expects one of: auto, default, opengl, software, glfw";
                return options;
            }
            options.backend = *backend;
        } else if (argument == "--page") {
            const auto text = value();
            const auto number = text ? parse_number(*text) : std::nullopt;
            if (!number || *number < 0 || *number != std::floor(*number) || *number > 1000) {
                options.error = "--page expects a page index such as 0";
                return options;
            }
            options.page = static_cast<int>(*number);
        } else if (argument == "--language") {
            const auto text = value();
            if (!text || text->empty()) {
                options.error = "--language expects a language code such as de";
                return options;
            }
            options.language = std::string(*text);
        } else {
            options.error = "unknown argument: " + std::string(arguments[i]);
            return options;
        }
    }

    return options;
}

std::string usage(std::string_view program_name)
{
    std::string text;
    text += "Usage: ";
    text += program_name;
    text += " [options]\n\n"
            "Options:\n"
            "  --backend <name>   auto      desktop OpenGL when available, else Slint's default (default)\n"
            "                     default   whatever Slint selects (honours SLINT_BACKEND)\n"
            "                     opengl    require an OpenGL 3.3 renderer\n"
            "                     software  Slint's software renderer\n"
            "                     glfw      the custom platform built on GLFW\n"
            "  --page <index>     page to open first (0 = Home)\n"
            "  --language <code>  bundled translation to select: en, de or fr\n"
            "  -h, --help         show this help\n";
    return text;
}

std::string_view to_string(BackendChoice choice) noexcept
{
    switch (choice) {
    case BackendChoice::Auto:
        return "auto";
    case BackendChoice::Default:
        return "default";
    case BackendChoice::OpenGL:
        return "opengl";
    case BackendChoice::Software:
        return "software";
    case BackendChoice::Glfw:
        return "glfw";
    }
    return "auto";
}

} // namespace showcase::core
