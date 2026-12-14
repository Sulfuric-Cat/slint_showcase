#include "showcase/core/options.h"

#include <catch2/catch_test_macros.hpp>

#include <initializer_list>
#include <string_view>
#include <vector>

using namespace showcase::core;

namespace {

Options parse(std::initializer_list<std::string_view> arguments)
{
    const std::vector<std::string_view> list(arguments);
    return parse_options(list);
}

} // namespace

TEST_CASE("no arguments give the defaults", "[options]")
{
    const Options options = parse({});
    CHECK(options.backend == BackendChoice::Auto);
    CHECK(options.page == 0);
    CHECK(options.language.empty());
    CHECK_FALSE(options.show_help);
    CHECK(options.error.empty());
}

TEST_CASE("values can follow the option or be attached with =", "[options]")
{
    const Options separate = parse({ "--backend", "glfw", "--page", "7", "--language", "de" });
    CHECK(separate.error.empty());
    CHECK(separate.backend == BackendChoice::Glfw);
    CHECK(separate.page == 7);
    CHECK(separate.language == "de");

    const Options attached = parse({ "--backend=opengl", "--page=3", "--language=fr" });
    CHECK(attached.error.empty());
    CHECK(attached.backend == BackendChoice::OpenGL);
    CHECK(attached.page == 3);
    CHECK(attached.language == "fr");
}

TEST_CASE("backend names are case-insensitive and have short forms", "[options]")
{
    CHECK(parse({ "--backend", "OpenGL" }).backend == BackendChoice::OpenGL);
    CHECK(parse({ "--backend", "gl" }).backend == BackendChoice::OpenGL);
    CHECK(parse({ "--backend", "sw" }).backend == BackendChoice::Software);
    CHECK(parse({ "--backend", "default" }).backend == BackendChoice::Default);
    CHECK(parse({ "--backend", "auto" }).backend == BackendChoice::Auto);
}

TEST_CASE("help is recognised", "[options]")
{
    CHECK(parse({ "--help" }).show_help);
    CHECK(parse({ "-h" }).show_help);
    CHECK(usage("showcase").find("--backend") != std::string::npos);
}

TEST_CASE("mistakes are reported instead of guessed at", "[options]")
{
    CHECK_FALSE(parse({ "--backend", "direct3d" }).error.empty());
    CHECK_FALSE(parse({ "--backend" }).error.empty());
    CHECK_FALSE(parse({ "--page", "two" }).error.empty());
    CHECK_FALSE(parse({ "--page", "-1" }).error.empty());
    CHECK_FALSE(parse({ "--page", "1.5" }).error.empty());
    CHECK_FALSE(parse({ "--page" }).error.empty());
    CHECK_FALSE(parse({ "--language=" }).error.empty());
    CHECK_FALSE(parse({ "--frobnicate" }).error.empty());
    CHECK_FALSE(parse({ "stray" }).error.empty());
}

TEST_CASE("to_string names every backend choice", "[options]")
{
    for (const BackendChoice choice : { BackendChoice::Auto, BackendChoice::Default, BackendChoice::OpenGL,
                                        BackendChoice::Software, BackendChoice::Glfw }) {
        const std::string_view name = to_string(choice);
        CHECK(parse({ "--backend", name }).backend == choice);
    }
}
