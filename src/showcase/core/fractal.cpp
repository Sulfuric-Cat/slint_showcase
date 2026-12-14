#include "showcase/core/fractal.h"

#include <algorithm>
#include <cmath>
#include <cstddef>

namespace showcase::core {

int mandelbrot_iterations(double re, double im, int max_iterations) noexcept
{
    double x = 0.0;
    double y = 0.0;
    int i = 0;
    while (i < max_iterations && x * x + y * y <= 4.0) {
        const double next_x = x * x - y * y + re;
        y = 2.0 * x * y + im;
        x = next_x;
        ++i;
    }
    return i;
}

Rgba fractal_color(int iterations, int max_iterations) noexcept
{
    if (max_iterations <= 0 || iterations >= max_iterations)
        return Rgba { 0, 0, 0, 255 };

    // A smooth cyclic palette; the square root spreads out the low counts.
    const double t = std::sqrt(static_cast<double>(iterations) / max_iterations);
    const auto channel = [t](double phase) {
        const double v = 0.5 + 0.5 * std::cos(6.28318530718 * (t * 1.5 + phase));
        return static_cast<std::uint8_t>(std::clamp(v * 255.0, 0.0, 255.0));
    };
    return Rgba { channel(0.00), channel(0.33), channel(0.67), 255 };
}

void render_mandelbrot(const FractalView &view, int width, int height, std::span<Rgba> pixels) noexcept
{
    if (width <= 0 || height <= 0)
        return;
    const auto count = static_cast<std::size_t>(width) * static_cast<std::size_t>(height);
    if (pixels.size() < count)
        return;

    const double zoom = view.zoom > 0.0 ? view.zoom : 1.0;
    const int max_iterations = std::max(1, view.max_iterations);
    // At zoom 1 the image spans 3.5 units horizontally; pixels are square.
    const double scale = 3.5 / zoom / width;

    for (int py = 0; py < height; ++py) {
        const double im = view.center_y + (py - height / 2.0) * scale;
        Rgba *row = pixels.data() + static_cast<std::size_t>(py) * static_cast<std::size_t>(width);
        for (int px = 0; px < width; ++px) {
            const double re = view.center_x + (px - width / 2.0) * scale;
            row[px] = fractal_color(mandelbrot_iterations(re, im, max_iterations), max_iterations);
        }
    }
}

} // namespace showcase::core
