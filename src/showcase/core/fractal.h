#pragma once

#include <cstdint>
#include <span>

namespace showcase::core {

/// The part of the complex plane to draw.
struct FractalView
{
    double center_x = -0.6;
    double center_y = 0.0;
    /// 1 shows the whole set; larger values zoom in.
    double zoom = 1.0;
    int max_iterations = 120;
};

/// One RGBA pixel, 8 bits per channel, in memory order.
struct Rgba
{
    std::uint8_t r = 0, g = 0, b = 0, a = 255;
    friend bool operator==(const Rgba &, const Rgba &) = default;
};

/// Number of iterations after which the point `(re, im)` escapes, or
/// `max_iterations` when it belongs to the Mandelbrot set.
[[nodiscard]] int mandelbrot_iterations(double re, double im, int max_iterations) noexcept;

/// Colour for a point that escaped after `iterations` of `max_iterations`.
/// Points inside the set are black.
[[nodiscard]] Rgba fractal_color(int iterations, int max_iterations) noexcept;

/// Renders the Mandelbrot set into `pixels`, a row-major `width * height` image.
/// Does nothing when the span is too small or a dimension is not positive.
void render_mandelbrot(const FractalView &view, int width, int height, std::span<Rgba> pixels) noexcept;

} // namespace showcase::core
