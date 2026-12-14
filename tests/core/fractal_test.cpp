#include "showcase/core/fractal.h"

#include <catch2/catch_test_macros.hpp>

#include <vector>

using namespace showcase::core;

TEST_CASE("points inside the Mandelbrot set never escape", "[fractal]")
{
    CHECK(mandelbrot_iterations(0.0, 0.0, 200) == 200);
    CHECK(mandelbrot_iterations(-1.0, 0.0, 200) == 200);
}

TEST_CASE("points far outside escape at once", "[fractal]")
{
    CHECK(mandelbrot_iterations(2.5, 2.5, 200) == 1);
    CHECK(mandelbrot_iterations(1.0, 1.0, 200) < 5);
}

TEST_CASE("points of the set are black and others are opaque colours", "[fractal]")
{
    CHECK(fractal_color(100, 100) == Rgba { 0, 0, 0, 255 });
    const Rgba outside = fractal_color(10, 100);
    CHECK(outside.a == 255);
    CHECK(outside != Rgba { 0, 0, 0, 255 });
    // Degenerate input must not divide by zero.
    CHECK(fractal_color(0, 0) == Rgba { 0, 0, 0, 255 });
}

TEST_CASE("render_mandelbrot fills the whole image", "[fractal]")
{
    constexpr int width = 64;
    constexpr int height = 40;
    const Rgba untouched { 1, 2, 3, 4 };
    std::vector<Rgba> pixels(static_cast<std::size_t>(width * height), untouched);

    render_mandelbrot(FractalView {}, width, height, pixels);

    for (const Rgba &pixel : pixels)
        REQUIRE(pixel != untouched);
    // The centre of the default view lies inside the set, the corner outside.
    CHECK(pixels[static_cast<std::size_t>(height / 2 * width + width / 2)] == Rgba { 0, 0, 0, 255 });
    CHECK(pixels[0] != Rgba { 0, 0, 0, 255 });
}

TEST_CASE("render_mandelbrot is symmetric about the real axis", "[fractal]")
{
    constexpr int width = 33;
    constexpr int height = 21;
    std::vector<Rgba> pixels(static_cast<std::size_t>(width * height));
    render_mandelbrot(FractalView { .center_x = -0.5, .center_y = 0.0, .zoom = 1.0, .max_iterations = 60 }, width,
                      height, pixels);

    // Row r lies (r - height / 2.0) pixels from the axis, row (height - r) the
    // same distance on the other side.
    for (int row = 1; row < height / 2; ++row) {
        for (int column = 0; column < width; ++column) {
            const auto top = static_cast<std::size_t>(row * width + column);
            const auto bottom = static_cast<std::size_t>((height - row) * width + column);
            REQUIRE(pixels[top] == pixels[bottom]);
        }
    }
}

TEST_CASE("render_mandelbrot ignores impossible requests", "[fractal]")
{
    const Rgba untouched { 9, 9, 9, 9 };
    std::vector<Rgba> pixels(10, untouched);

    render_mandelbrot(FractalView {}, 0, 10, pixels);
    render_mandelbrot(FractalView {}, 10, -1, pixels);
    // The span is smaller than width * height.
    render_mandelbrot(FractalView {}, 10, 10, pixels);

    for (const Rgba &pixel : pixels)
        CHECK(pixel == untouched);
}

TEST_CASE("a non-positive zoom or iteration count falls back to something drawable", "[fractal]")
{
    std::vector<Rgba> pixels(16);
    render_mandelbrot(FractalView { .center_x = 0, .center_y = 0, .zoom = 0.0, .max_iterations = 0 }, 4, 4, pixels);
    for (const Rgba &pixel : pixels)
        CHECK(pixel.a == 255);
}
