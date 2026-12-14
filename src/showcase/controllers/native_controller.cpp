#include "showcase/controllers/native_controller.h"

#include "showcase/core/fractal.h"
#include "showcase/core/text.h"

#include <array>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <ctime>
#include <span>
#include <string_view>
#include <vector>

namespace showcase {

namespace {

// core::render_mandelbrot() writes straight into Slint's pixel buffer.
static_assert(sizeof(core::Rgba) == sizeof(slint::Rgba8Pixel));
static_assert(alignof(core::Rgba) == alignof(slint::Rgba8Pixel));

std::string compiler_description()
{
#if defined(__clang__) && defined(_MSC_VER)
    return "clang-cl " __clang_version__ " (MSVC ABI)";
#elif defined(__clang__)
    return "Clang " __clang_version__;
#elif defined(__GNUC__)
    return "GCC " __VERSION__;
#elif defined(_MSC_VER)
    return "MSVC " + std::to_string(_MSC_VER);
#else
    return "unknown compiler";
#endif
}

std::vector<slint::SharedString> enabled_features()
{
    std::vector<slint::SharedString> features;
#if defined(SLINT_FEATURE_INTERPRETER)
    features.emplace_back("interpreter");
#endif
#if defined(SLINT_FEATURE_BACKEND_WINIT)
    features.emplace_back("winit");
#endif
#if defined(SLINT_FEATURE_BACKEND_QT)
    features.emplace_back("qt");
#endif
#if defined(SLINT_FEATURE_RENDERER_FEMTOVG)
    features.emplace_back("femtovg");
#endif
#if defined(SLINT_FEATURE_RENDERER_SKIA)
    features.emplace_back("skia");
#endif
#if defined(SLINT_FEATURE_RENDERER_SOFTWARE)
    features.emplace_back("software");
#endif
#if defined(SLINT_FEATURE_ACCESSIBILITY)
    features.emplace_back("accessibility");
#endif
#if defined(SHOWCASE_SLINT_HAS_SYSTEM_TRAY)
    features.emplace_back("system-tray");
#endif
#if defined(SHOWCASE_HAS_OPENGL)
    features.emplace_back("glad");
#endif
#if defined(SHOWCASE_HAS_GLFW)
    features.emplace_back("glfw");
#endif
    return features;
}

std::string local_time()
{
    const std::time_t now = std::time(nullptr);
    std::tm parts {};
#if defined(_WIN32)
    localtime_s(&parts, &now);
#else
    localtime_r(&now, &parts);
#endif
    std::array<char, 16> text {};
    std::strftime(text.data(), text.size(), "%H:%M:%S", &parts);
    return text.data();
}

// xorshift64*: a small generator, so the worker does not depend on <random>'s
// implementation-defined distributions.
double next_unit(std::uint64_t &state)
{
    state ^= state >> 12;
    state ^= state << 25;
    state ^= state >> 27;
    return static_cast<double>((state * 0x2545F4914F6CDD1DULL) >> 11) / 9007199254740992.0;
}

/// Runs on the worker thread: estimates pi by sampling, and reports through
/// the event loop. Nothing here touches the UI directly.
void estimate_pi(slint::ComponentWeakHandle<ui::AppWindow> app, std::shared_ptr<std::atomic<bool>> cancel)
{
    constexpr int chunks = 50;
    constexpr long long samples_per_chunk = 400'000;
    std::uint64_t random_state = 0x9E3779B97F4A7C15ULL;
    long long inside = 0;
    long long total = 0;

    for (int chunk = 1; chunk <= chunks; ++chunk) {
        if (cancel->load()) {
            slint::invoke_from_event_loop([app] {
                if (auto locked = app.lock()) {
                    const auto &native = (*locked)->global<ui::Native>();
                    native.set_work_state(ui::WorkState::Cancelled);
                    native.set_work_result("cancelled by the user");
                }
            });
            return;
        }

        for (long long i = 0; i < samples_per_chunk; ++i) {
            const double x = next_unit(random_state);
            const double y = next_unit(random_state);
            inside += (x * x + y * y <= 1.0) ? 1 : 0;
        }
        total += samples_per_chunk;
        // Slow enough to watch.
        std::this_thread::sleep_for(std::chrono::milliseconds(30));

        const float progress = static_cast<float>(chunk) / static_cast<float>(chunks);
        const double estimate = 4.0 * static_cast<double>(inside) / static_cast<double>(total);
        // The lambda runs later, on the thread that runs the event loop.
        slint::invoke_from_event_loop([app, progress, estimate, total, done = chunk == chunks] {
            if (auto locked = app.lock()) {
                const auto &native = (*locked)->global<ui::Native>();
                std::array<char, 96> text {};
                std::snprintf(text.data(), text.size(), "pi is about %.6f after %lld samples", estimate, total);
                native.set_work_progress(progress);
                native.set_work_result(text.data());
                if (done)
                    native.set_work_state(ui::WorkState::Finished);
            }
        });
    }
}

} // namespace

NativeController::NativeController(const slint::ComponentHandle<ui::AppWindow> &app,
                                   const std::string &backend_description)
    : app_(app), cancel_requested_(std::make_shared<std::atomic<bool>>(false))
{
    const auto &native = app->global<ui::Native>();

    // --- A struct with a model field ----------------------------------------------
    native.set_build(ui::BuildInfo {
            .slint_version = SLINT_VERSION_STRING,
            .compiler = slint::SharedString(compiler_description()),
            .build_type = SHOWCASE_BUILD_TYPE,
            .backend = slint::SharedString(backend_description),
            .features = std::make_shared<slint::VectorModel<slint::SharedString>>(enabled_features()),
    });

    // --- Worker thread ------------------------------------------------------------
    native.on_start_work([this] { start_work(); });
    native.on_cancel_work([this] { cancel_requested_->store(true); });

    // --- slint::Timer -------------------------------------------------------------
    native.on_set_clock_running([this](bool running) { set_clock_running(running); });
    native.set_clock(slint::SharedString(local_time()));
    set_clock_running(true);

    // --- Pixel buffers ------------------------------------------------------------
    native.on_render_fractal([weak = app_](const ui::FractalView &view, int width, int height) {
        const auto locked = weak.lock();
        if (!locked || width <= 0 || height <= 0 || width > 4096 || height > 4096)
            return;
        const auto started = std::chrono::steady_clock::now();

        slint::SharedPixelBuffer<slint::Rgba8Pixel> buffer(static_cast<uint32_t>(width), static_cast<uint32_t>(height));
        const core::FractalView core_view { .center_x = view.center_x,
                                            .center_y = view.center_y,
                                            .zoom = view.zoom,
                                            .max_iterations = view.iterations };
        core::render_mandelbrot(core_view, width, height,
                                std::span<core::Rgba>(reinterpret_cast<core::Rgba *>(buffer.begin()),
                                                      static_cast<size_t>(width) * static_cast<size_t>(height)));

        const auto elapsed =
                std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - started);
        std::array<char, 160> info {};
        std::snprintf(info.data(), info.size(), "%d x %d pixels, %d iterations, zoom %.1fx, rendered in %lld ms",
                      width, height, view.iterations, static_cast<double>(view.zoom),
                      static_cast<long long>(elapsed.count()));

        const auto &global = (*locked)->global<ui::Native>();
        // An Image shares the buffer; no pixels are copied here.
        global.set_fractal(slint::Image(buffer));
        global.set_fractal_info(info.data());
    });

    // --- Decoding images at run time -----------------------------------------------
    native.on_load_image([this] {
        const auto locked = app_.lock();
        if (!locked)
            return;
        // An SVG document built in memory; any PNG, JPEG, ... bytes work the same way.
        const int hue = (images_loaded_++ * 47) % 360;
        std::array<char, 512> svg {};
        const int length = std::snprintf(
                svg.data(), svg.size(),
                "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 64 64'>"
                "<rect width='64' height='64' rx='14' fill='hsl(%d,70%%,50%%)'/>"
                "<circle cx='32' cy='32' r='18' fill='none' stroke='white' stroke-width='5'/>"
                "<circle cx='32' cy='32' r='6' fill='white'/></svg>",
                hue);
        const slint::Image image = slint::Image::load_from_data(
                std::span<const uint8_t>(reinterpret_cast<const uint8_t *>(svg.data()), static_cast<size_t>(length)),
                "svg");

        std::string info = "load_from_data(): " + std::to_string(length) + " bytes of SVG, hue " + std::to_string(hue);
        if (const auto pixels = image.to_rgba8())
            info += ", to_rgba8() gives " + std::to_string(pixels->width()) + " x " + std::to_string(pixels->height());
        info += image.path() ? ", loaded from a file" : ", no file path";

        const auto &global = (*locked)->global<ui::Native>();
        global.set_loaded_image(image);
        global.set_loaded_image_info(slint::SharedString(info));
    });

    // --- Pure callbacks, usable in bindings -----------------------------------------
    native.on_contrast_color([](slint::Color background) {
        const double luminance = 0.299 * background.red() + 0.587 * background.green() + 0.114 * background.blue();
        return luminance > 150.0 ? slint::Color::from_rgb_uint8(0, 0, 0) : slint::Color::from_rgb_uint8(255, 255, 255);
    });
    native.on_describe_color([](slint::Color color) {
        std::array<char, 16> text {};
        std::snprintf(text.data(), text.size(), "#%02x%02x%02x", color.red(), color.green(), color.blue());
        return slint::SharedString(text.data());
    });
    native.on_parse_markdown([](const slint::SharedString &source) {
        // from_markdown() rejects syntax StyledText cannot show, such as headings.
        if (auto styled = slint::StyledText::from_markdown(std::string_view(source)))
            return *styled;
        return slint::StyledText::from_plain_text(std::string_view(source));
    });
    native.on_keys_from_parts([](const std::shared_ptr<slint::Model<slint::SharedString>> &parts) {
        std::vector<slint::SharedString> names;
        for (size_t row = 0; parts && row < parts->row_count(); ++row) {
            if (auto name = parts->row_data(row))
                names.push_back(*name);
        }
        return slint::Keys::from_parts(names).value_or(slint::Keys());
    });
    native.on_format_bytes([](float bytes) { return slint::SharedString(core::format_bytes(bytes)); });
}

NativeController::~NativeController()
{
    stop_work();
}

void NativeController::start_work()
{
    stop_work();
    const auto locked = app_.lock();
    if (!locked)
        return;
    const auto &native = (*locked)->global<ui::Native>();
    native.set_work_state(ui::WorkState::Running);
    native.set_work_progress(0.0f);
    native.set_work_result("working on a background thread");

    // A fresh flag per run: a finished run cannot cancel the next one.
    cancel_requested_ = std::make_shared<std::atomic<bool>>(false);
    worker_ = std::thread(estimate_pi, app_, cancel_requested_);
}

void NativeController::stop_work()
{
    cancel_requested_->store(true);
    if (worker_.joinable())
        worker_.join();
}

void NativeController::set_clock_running(bool running)
{
    if (!running) {
        clock_.stop();
        return;
    }
    clock_.start(slint::TimerMode::Repeated, std::chrono::milliseconds(250), [this] {
        if (const auto locked = app_.lock()) {
            const auto &native = (*locked)->global<ui::Native>();
            native.set_clock(slint::SharedString(local_time()));
            native.set_clock_ticks(++clock_ticks_);
        }
    });
}

} // namespace showcase
