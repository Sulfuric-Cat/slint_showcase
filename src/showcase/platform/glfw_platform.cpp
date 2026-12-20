#include "showcase/platform/glfw_platform.h"

#include "showcase/gl/shader.h"

// glad before GLFW: GLFW would otherwise pull in the system's OpenGL header,
// which glad refuses to follow. (The build also defines GLFW_INCLUDE_NONE.)
#include <glad/gl.h>

#include <GLFW/glfw3.h>

#include <slint-platform.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <memory>
#include <mutex>
#include <optional>
#include <span>
#include <string>
#include <string_view>
#include <vector>

namespace showcase::platform {

namespace {

namespace key_codes = slint::platform::key_codes;

// The frame is one texture stretched over the window; v is flipped because the
// pixel buffer's first row is the top of the image.
constexpr const char *blit_vertex_shader = R"(#version 330 core
out vec2 v_uv;
void main()
{
    vec2 corner = vec2(float((gl_VertexID << 1) & 2), float(gl_VertexID & 2));
    v_uv = vec2(corner.x, 1.0 - corner.y);
    gl_Position = vec4(corner * 2.0 - 1.0, 0.0, 1.0);
}
)";

constexpr const char *blit_fragment_shader = R"(#version 330 core
uniform sampler2D u_frame;
in vec2 v_uv;
out vec4 color;
void main()
{
    color = vec4(texture(u_frame, v_uv).rgb, 1.0);
}
)";

// Logical pixels scrolled per wheel notch.
constexpr float wheel_step = 48.0f;

slint::SharedString to_shared(std::u8string_view text)
{
    return slint::SharedString(text);
}

/// The Slint key text for a GLFW key that does not produce a character.
std::optional<std::u8string_view> special_key(int key)
{
    switch (key) {
    case GLFW_KEY_BACKSPACE:
        return key_codes::Backspace;
    case GLFW_KEY_TAB:
        return key_codes::Tab;
    case GLFW_KEY_ENTER:
    case GLFW_KEY_KP_ENTER:
        return key_codes::Return;
    case GLFW_KEY_ESCAPE:
        return key_codes::Escape;
    case GLFW_KEY_DELETE:
        return key_codes::Delete;
    case GLFW_KEY_INSERT:
        return key_codes::Insert;
    case GLFW_KEY_LEFT:
        return key_codes::LeftArrow;
    case GLFW_KEY_RIGHT:
        return key_codes::RightArrow;
    case GLFW_KEY_UP:
        return key_codes::UpArrow;
    case GLFW_KEY_DOWN:
        return key_codes::DownArrow;
    case GLFW_KEY_HOME:
        return key_codes::Home;
    case GLFW_KEY_END:
        return key_codes::End;
    case GLFW_KEY_PAGE_UP:
        return key_codes::PageUp;
    case GLFW_KEY_PAGE_DOWN:
        return key_codes::PageDown;
    case GLFW_KEY_LEFT_SHIFT:
        return key_codes::Shift;
    case GLFW_KEY_RIGHT_SHIFT:
        return key_codes::ShiftR;
    case GLFW_KEY_LEFT_CONTROL:
        return key_codes::Control;
    case GLFW_KEY_RIGHT_CONTROL:
        return key_codes::ControlR;
    case GLFW_KEY_LEFT_ALT:
        return key_codes::Alt;
    case GLFW_KEY_RIGHT_ALT:
        return key_codes::AltGr;
    case GLFW_KEY_LEFT_SUPER:
        return key_codes::Meta;
    case GLFW_KEY_RIGHT_SUPER:
        return key_codes::MetaR;
    case GLFW_KEY_MENU:
        return key_codes::Menu;
    case GLFW_KEY_F1:
        return key_codes::F1;
    case GLFW_KEY_F2:
        return key_codes::F2;
    case GLFW_KEY_F3:
        return key_codes::F3;
    case GLFW_KEY_F4:
        return key_codes::F4;
    case GLFW_KEY_F5:
        return key_codes::F5;
    case GLFW_KEY_F6:
        return key_codes::F6;
    case GLFW_KEY_F7:
        return key_codes::F7;
    case GLFW_KEY_F8:
        return key_codes::F8;
    case GLFW_KEY_F9:
        return key_codes::F9;
    case GLFW_KEY_F10:
        return key_codes::F10;
    case GLFW_KEY_F11:
        return key_codes::F11;
    case GLFW_KEY_F12:
        return key_codes::F12;
    default:
        return std::nullopt;
    }
}

slint::PointerEventButton pointer_button(int glfw_button)
{
    switch (glfw_button) {
    case GLFW_MOUSE_BUTTON_LEFT:
        return slint::PointerEventButton::Left;
    case GLFW_MOUSE_BUTTON_RIGHT:
        return slint::PointerEventButton::Right;
    case GLFW_MOUSE_BUTTON_MIDDLE:
        return slint::PointerEventButton::Middle;
    default:
        return slint::PointerEventButton::Other;
    }
}

/// UTF-8 encoding of one Unicode code point.
std::string utf8(unsigned int code_point)
{
    std::string text;
    if (code_point < 0x80) {
        text += static_cast<char>(code_point);
    } else if (code_point < 0x800) {
        text += static_cast<char>(0xC0 | (code_point >> 6));
        text += static_cast<char>(0x80 | (code_point & 0x3F));
    } else if (code_point < 0x10000) {
        text += static_cast<char>(0xE0 | (code_point >> 12));
        text += static_cast<char>(0x80 | ((code_point >> 6) & 0x3F));
        text += static_cast<char>(0x80 | (code_point & 0x3F));
    } else {
        text += static_cast<char>(0xF0 | (code_point >> 18));
        text += static_cast<char>(0x80 | ((code_point >> 12) & 0x3F));
        text += static_cast<char>(0x80 | ((code_point >> 6) & 0x3F));
        text += static_cast<char>(0x80 | (code_point & 0x3F));
    }
    return text;
}

class GlfwPlatform;

/// One Slint window shown in one GLFW window.
class GlfwWindowAdapter final : public slint::platform::WindowAdapter
{
public:
    explicit GlfwWindowAdapter(GlfwPlatform &platform);
    ~GlfwWindowAdapter() override;

    GlfwWindowAdapter(const GlfwWindowAdapter &) = delete;
    GlfwWindowAdapter &operator=(const GlfwWindowAdapter &) = delete;

    // --- slint::platform::WindowAdapter ---
    void set_visible(bool visible) override;
    void request_redraw() override;
    slint::PhysicalSize size() override;
    void set_size(slint::PhysicalSize size) override;
    void set_position(slint::PhysicalPosition position) override;
    void update_window_properties(const WindowProperties &properties) override;
    slint::platform::AbstractRenderer &renderer() override { return renderer_; }

    [[nodiscard]] bool is_visible() const { return visible_; }
    /// Renders and presents a frame when something changed since the last one.
    void render_if_needed();

private:
    static GlfwWindowAdapter *from(GLFWwindow *window)
    {
        return static_cast<GlfwWindowAdapter *>(glfwGetWindowUserPointer(window));
    }

    void install_callbacks();
    bool create_gl_resources();
    /// Framebuffer pixels per screen coordinate (1 on Windows and X11, the
    /// scale factor on macOS and Wayland).
    [[nodiscard]] float pixels_per_screen_unit() const;
    [[nodiscard]] float scale_factor() const;
    [[nodiscard]] slint::LogicalPosition logical_cursor() const;
    void sync_geometry();
    void on_key(int key, int scancode, int action, int mods);

    GlfwPlatform &platform_;
    GLFWwindow *window_ = nullptr;
    slint::platform::SoftwareRenderer renderer_ { slint::platform::SoftwareRenderer::RepaintBufferType::ReusedBuffer };

    // The frame rendered by Slint, and the texture it is uploaded to.
    std::vector<slint::Rgb8Pixel> pixels_;
    int buffer_width_ = 0;
    int buffer_height_ = 0;
    GLuint texture_ = 0;
    GLuint program_ = 0;
    GLuint vertex_array_ = 0;

    bool visible_ = false;
    bool shown_once_ = false;
    bool needs_redraw_ = true;
    bool fullscreen_ = false;
    slint::LogicalSize preferred_size_ { { 0.0f, 0.0f } };
    double cursor_x_ = 0.0;
    double cursor_y_ = 0.0;
};

class GlfwPlatform final : public slint::platform::Platform
{
public:
    GlfwPlatform() = default;
    ~GlfwPlatform() override { glfwTerminate(); }

    // --- slint::platform::Platform ---
    std::unique_ptr<slint::platform::WindowAdapter> create_window_adapter() override
    {
        return std::make_unique<GlfwWindowAdapter>(*this);
    }

    void set_clipboard_text(const slint::SharedString &text, Clipboard clipboard) override
    {
        if (clipboard == Clipboard::DefaultClipboard)
            glfwSetClipboardString(nullptr, text.data());
    }

    std::optional<slint::SharedString> clipboard_text(Clipboard clipboard) override
    {
        if (clipboard != Clipboard::DefaultClipboard)
            return std::nullopt;
        if (const char *text = glfwGetClipboardString(nullptr))
            return slint::SharedString(text);
        return std::nullopt;
    }

    void run_event_loop() override
    {
        quit_requested_ = false;
        bool had_visible_window = false;

        while (!quit_requested_) {
            // Fires due timers and advances animations; this may mark windows dirty.
            slint::platform::update_timers_and_animations();
            run_pending_tasks();

            bool any_visible = false;
            bool animating = false;
            // Rendering can close or open windows: iterate over a copy.
            const std::vector<GlfwWindowAdapter *> windows = windows_;
            for (GlfwWindowAdapter *window : windows) {
                if (std::find(windows_.begin(), windows_.end(), window) == windows_.end())
                    continue;
                window->render_if_needed();
                if (window->is_visible()) {
                    any_visible = true;
                    animating = animating || window->window().has_active_animations();
                }
            }

            had_visible_window = had_visible_window || any_visible;
            if (quit_requested_ || (had_visible_window && !any_visible))
                break;

            if (animating) {
                // The buffer swap paces the loop (swap interval 1); just drain the queue.
                glfwPollEvents();
            } else if (const auto timeout = slint::platform::duration_until_next_timer_update()) {
                glfwWaitEventsTimeout(std::max(0.001, static_cast<double>(timeout->count()) / 1000.0));
            } else {
                glfwWaitEvents();
            }
        }
    }

    void quit_event_loop() override
    {
        quit_requested_ = true;
        glfwPostEmptyEvent();
    }

    // May be called from any thread.
    void run_in_event_loop(Task task) override
    {
        {
            const std::lock_guard lock(tasks_mutex_);
            tasks_.push_back(std::move(task));
        }
        glfwPostEmptyEvent();
    }

    void add_window(GlfwWindowAdapter *window) { windows_.push_back(window); }
    void remove_window(GlfwWindowAdapter *window) { std::erase(windows_, window); }

    /// glad is loaded once, with the first context.
    bool ensure_gl_loaded()
    {
        if (!gl_loaded_)
            gl_loaded_ = gladLoadGL(glfwGetProcAddress) != 0;
        return gl_loaded_;
    }

private:
    void run_pending_tasks()
    {
        std::vector<Task> tasks;
        {
            const std::lock_guard lock(tasks_mutex_);
            tasks.swap(tasks_);
        }
        for (Task &task : tasks)
            std::move(task).run();
    }

    std::vector<GlfwWindowAdapter *> windows_;
    std::mutex tasks_mutex_;
    std::vector<Task> tasks_;
    bool quit_requested_ = false;
    bool gl_loaded_ = false;
};

// --- GlfwWindowAdapter ---------------------------------------------------------

GlfwWindowAdapter::GlfwWindowAdapter(GlfwPlatform &platform)
    : platform_(platform)
{
    glfwDefaultWindowHints();
    glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_API);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
    // Sizes are given for a scale factor of 1; let GLFW apply the monitor's.
    glfwWindowHint(GLFW_SCALE_TO_MONITOR, GLFW_TRUE);

    window_ = glfwCreateWindow(800, 600, "Slint", nullptr, nullptr);
    if (window_ == nullptr) {
        std::fputs("GLFW platform: could not create a window with an OpenGL 3.3 context\n", stderr);
        return;
    }
    glfwSetWindowUserPointer(window_, this);
    install_callbacks();
    create_gl_resources();
    platform_.add_window(this);
}

GlfwWindowAdapter::~GlfwWindowAdapter()
{
    platform_.remove_window(this);
    if (window_ == nullptr)
        return;
    glfwMakeContextCurrent(window_);
    if (texture_ != 0)
        glDeleteTextures(1, &texture_);
    if (program_ != 0)
        glDeleteProgram(program_);
    if (vertex_array_ != 0)
        glDeleteVertexArrays(1, &vertex_array_);
    glfwMakeContextCurrent(nullptr);
    glfwDestroyWindow(window_);
}

bool GlfwWindowAdapter::create_gl_resources()
{
    glfwMakeContextCurrent(window_);
    glfwSwapInterval(1);
    if (!platform_.ensure_gl_loaded()) {
        std::fputs("GLFW platform: glad could not load OpenGL\n", stderr);
        return false;
    }

    std::string log;
    program_ = gl::build_program(blit_vertex_shader, blit_fragment_shader, log);
    if (program_ == 0) {
        std::fprintf(stderr, "GLFW platform: %s\n", log.c_str());
        return false;
    }
    glGenVertexArrays(1, &vertex_array_);
    glGenTextures(1, &texture_);
    glBindTexture(GL_TEXTURE_2D, texture_);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    return true;
}

void GlfwWindowAdapter::install_callbacks()
{
    glfwSetFramebufferSizeCallback(window_, [](GLFWwindow *window, int, int) { from(window)->sync_geometry(); });
    glfwSetWindowContentScaleCallback(window_, [](GLFWwindow *window, float, float) { from(window)->sync_geometry(); });
    glfwSetWindowRefreshCallback(window_, [](GLFWwindow *window) {
        // Sent while the user resizes the window, when the event loop is
        // blocked on some systems: paint right away.
        auto *adapter = from(window);
        adapter->needs_redraw_ = true;
        adapter->render_if_needed();
    });
    glfwSetWindowCloseCallback(window_, [](GLFWwindow *window) {
        // Slint decides (Window::on_close_requested) and hides the window itself.
        glfwSetWindowShouldClose(window, GLFW_FALSE);
        from(window)->window().dispatch_close_requested_event();
    });
    glfwSetWindowFocusCallback(window_, [](GLFWwindow *window, int focused) {
        from(window)->window().dispatch_window_active_changed_event(focused == GLFW_TRUE);
    });
    glfwSetCursorPosCallback(window_, [](GLFWwindow *window, double x, double y) {
        auto *adapter = from(window);
        adapter->cursor_x_ = x;
        adapter->cursor_y_ = y;
        adapter->window().dispatch_pointer_move_event(adapter->logical_cursor());
    });
    glfwSetCursorEnterCallback(window_, [](GLFWwindow *window, int entered) {
        if (entered == GLFW_FALSE)
            from(window)->window().dispatch_pointer_exit_event();
    });
    glfwSetMouseButtonCallback(window_, [](GLFWwindow *window, int button, int action, int) {
        auto *adapter = from(window);
        if (action == GLFW_PRESS)
            adapter->window().dispatch_pointer_press_event(adapter->logical_cursor(), pointer_button(button));
        else
            adapter->window().dispatch_pointer_release_event(adapter->logical_cursor(), pointer_button(button));
    });
    glfwSetScrollCallback(window_, [](GLFWwindow *window, double dx, double dy) {
        auto *adapter = from(window);
        adapter->window().dispatch_pointer_scroll_event(
            adapter->logical_cursor(), static_cast<float>(dx) * wheel_step, static_cast<float>(dy) * wheel_step);
    });
    glfwSetKeyCallback(window_, [](GLFWwindow *window, int key, int scancode, int action, int mods) {
        from(window)->on_key(key, scancode, action, mods);
    });
    glfwSetCharCallback(window_, [](GLFWwindow *window, unsigned int code_point) {
        // Text input: one press/release pair per character typed.
        const slint::SharedString text(utf8(code_point));
        auto *adapter = from(window);
        adapter->window().dispatch_key_press_event(text);
        adapter->window().dispatch_key_release_event(text);
    });
}

void GlfwWindowAdapter::on_key(int key, int scancode, int action, int mods)
{
    slint::SharedString text;
    if (key == GLFW_KEY_TAB && (mods & GLFW_MOD_SHIFT) != 0) {
        text = to_shared(key_codes::Backtab);
    } else if (const auto special = special_key(key)) {
        text = to_shared(*special);
    } else if ((mods & (GLFW_MOD_CONTROL | GLFW_MOD_ALT | GLFW_MOD_SUPER)) != 0) {
        // Shortcuts such as Ctrl+C never reach the character callback.
        const char *name = glfwGetKeyName(key, scancode);
        if (name == nullptr)
            return;
        text = slint::SharedString(name);
    } else {
        // A printable key: the character callback delivers it.
        return;
    }

    switch (action) {
    case GLFW_PRESS:
        window().dispatch_key_press_event(text);
        break;
    case GLFW_REPEAT:
        window().dispatch_key_press_repeat_event(text);
        break;
    default:
        window().dispatch_key_release_event(text);
        break;
    }
}

float GlfwWindowAdapter::pixels_per_screen_unit() const
{
    int window_width = 0, window_height = 0, framebuffer_width = 0, framebuffer_height = 0;
    glfwGetWindowSize(window_, &window_width, &window_height);
    glfwGetFramebufferSize(window_, &framebuffer_width, &framebuffer_height);
    return window_width > 0 && framebuffer_width > 0
        ? static_cast<float>(framebuffer_width) / static_cast<float>(window_width)
        : 1.0f;
}

float GlfwWindowAdapter::scale_factor() const
{
    float x_scale = 1.0f, y_scale = 1.0f;
    glfwGetWindowContentScale(window_, &x_scale, &y_scale);
    return x_scale > 0.0f ? x_scale : 1.0f;
}

slint::LogicalPosition GlfwWindowAdapter::logical_cursor() const
{
    // GLFW reports the cursor in screen coordinates.
    const float to_logical = pixels_per_screen_unit() / scale_factor();
    return slint::LogicalPosition(
        { static_cast<float>(cursor_x_) * to_logical, static_cast<float>(cursor_y_) * to_logical });
}

void GlfwWindowAdapter::sync_geometry()
{
    // Tell Slint the scale factor and the window's size in logical pixels.
    int width = 0, height = 0;
    glfwGetFramebufferSize(window_, &width, &height);
    const float scale = scale_factor();
    window().dispatch_scale_factor_change_event(scale);
    window().dispatch_resize_event(
        slint::LogicalSize({ static_cast<float>(width) / scale, static_cast<float>(height) / scale }));
    needs_redraw_ = true;
}

void GlfwWindowAdapter::set_visible(bool visible)
{
    if (window_ == nullptr || visible == visible_)
        return;
    visible_ = visible;

    if (!visible) {
        glfwHideWindow(window_);
        glfwPostEmptyEvent();
        return;
    }

    if (!shown_once_) {
        shown_once_ = true;
        // Open at the size the component asks for.
        if (preferred_size_.width > 0 && preferred_size_.height > 0) {
            const float scale = scale_factor();
            set_size(slint::PhysicalSize({ static_cast<uint32_t>(std::lround(preferred_size_.width * scale)),
                static_cast<uint32_t>(std::lround(preferred_size_.height * scale)) }));
        }
    }
    glfwShowWindow(window_);
    sync_geometry();
    glfwPostEmptyEvent();
}

void GlfwWindowAdapter::request_redraw()
{
    needs_redraw_ = true;
    // Wake the event loop in case it is waiting.
    glfwPostEmptyEvent();
}

slint::PhysicalSize GlfwWindowAdapter::size()
{
    int width = 0, height = 0;
    if (window_ != nullptr)
        glfwGetFramebufferSize(window_, &width, &height);
    return slint::PhysicalSize(
        { static_cast<uint32_t>(std::max(0, width)), static_cast<uint32_t>(std::max(0, height)) });
}

void GlfwWindowAdapter::set_size(slint::PhysicalSize size)
{
    if (window_ == nullptr)
        return;
    const float ratio = pixels_per_screen_unit();
    glfwSetWindowSize(window_, static_cast<int>(std::lround(static_cast<float>(size.width) / ratio)),
        static_cast<int>(std::lround(static_cast<float>(size.height) / ratio)));
}

void GlfwWindowAdapter::set_position(slint::PhysicalPosition position)
{
    if (window_ == nullptr)
        return;
    const float ratio = pixels_per_screen_unit();
    glfwSetWindowPos(window_, static_cast<int>(std::lround(static_cast<float>(position.x) / ratio)),
        static_cast<int>(std::lround(static_cast<float>(position.y) / ratio)));
}

void GlfwWindowAdapter::update_window_properties(const WindowProperties &properties)
{
    if (window_ == nullptr)
        return;

    glfwSetWindowTitle(window_, properties.title().data());

    // Layout constraints are logical sizes; GLFW wants screen coordinates.
    const auto constraints = properties.layout_constraints();
    preferred_size_ = constraints.preferred;
    const float to_screen = scale_factor() / pixels_per_screen_unit();
    const auto screen = [to_screen](float logical) {
        return logical > 0.0f && logical < 100000.0f ? static_cast<int>(std::lround(logical * to_screen))
                                                     : GLFW_DONT_CARE;
    };
    glfwSetWindowSizeLimits(window_, constraints.min ? screen(constraints.min->width) : GLFW_DONT_CARE,
        constraints.min ? screen(constraints.min->height) : GLFW_DONT_CARE,
        constraints.max ? screen(constraints.max->width) : GLFW_DONT_CARE,
        constraints.max ? screen(constraints.max->height) : GLFW_DONT_CARE);

    if (properties.is_fullscreen() != fullscreen_) {
        fullscreen_ = properties.is_fullscreen();
        if (GLFWmonitor *monitor = glfwGetPrimaryMonitor(); fullscreen_ && monitor != nullptr) {
            const GLFWvidmode *mode = glfwGetVideoMode(monitor);
            glfwSetWindowMonitor(window_, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
        } else {
            glfwSetWindowMonitor(window_, nullptr, 80, 80, 1180, 800, GLFW_DONT_CARE);
        }
    }
    if (!fullscreen_) {
        if (properties.is_minimized())
            glfwIconifyWindow(window_);
        else if (properties.is_maximized())
            glfwMaximizeWindow(window_);
        else if (glfwGetWindowAttrib(window_, GLFW_MAXIMIZED) == GLFW_TRUE
            || glfwGetWindowAttrib(window_, GLFW_ICONIFIED) == GLFW_TRUE)
            glfwRestoreWindow(window_);
    }
}

void GlfwWindowAdapter::render_if_needed()
{
    if (window_ == nullptr || program_ == 0 || !visible_ || !needs_redraw_)
        return;
    needs_redraw_ = false;

    int width = 0, height = 0;
    glfwGetFramebufferSize(window_, &width, &height);
    if (width <= 0 || height <= 0)
        return; // minimised

    glfwMakeContextCurrent(window_);
    glBindTexture(GL_TEXTURE_2D, texture_);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    const bool resized = width != buffer_width_ || height != buffer_height_;
    if (resized) {
        buffer_width_ = width;
        buffer_height_ = height;
        pixels_.assign(static_cast<std::size_t>(width) * static_cast<std::size_t>(height), slint::Rgb8Pixel {});
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB8, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, nullptr);
    }

    // Slint paints the regions that changed into the buffer (it holds the previous frame).
    const auto dirty = renderer_.render(std::span<slint::Rgb8Pixel>(pixels_), static_cast<std::size_t>(width));

    // Upload what changed; after a resize the whole (new) texture.
    int x = 0, y = 0, dirty_width = width, dirty_height = height;
    if (!resized) {
        const auto origin = dirty.bounding_box_origin();
        const auto extent = dirty.bounding_box_size();
        x = std::clamp(static_cast<int>(origin.x), 0, width);
        y = std::clamp(static_cast<int>(origin.y), 0, height);
        dirty_width = std::clamp(static_cast<int>(extent.width), 0, width - x);
        dirty_height = std::clamp(static_cast<int>(extent.height), 0, height - y);
    }
    if (dirty_width > 0 && dirty_height > 0) {
        glPixelStorei(GL_UNPACK_ROW_LENGTH, width);
        glPixelStorei(GL_UNPACK_SKIP_PIXELS, x);
        glPixelStorei(GL_UNPACK_SKIP_ROWS, y);
        glTexSubImage2D(GL_TEXTURE_2D, 0, x, y, dirty_width, dirty_height, GL_RGB, GL_UNSIGNED_BYTE, pixels_.data());
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
        glPixelStorei(GL_UNPACK_SKIP_PIXELS, 0);
        glPixelStorei(GL_UNPACK_SKIP_ROWS, 0);
    }

    glViewport(0, 0, width, height);
    glUseProgram(program_);
    glBindVertexArray(vertex_array_);
    glDrawArrays(GL_TRIANGLES, 0, 3);
    glfwSwapBuffers(window_);

    if (resized) {
        // Some OpenGL drivers (Mesa on X11) notice a drawable's new size only
        // with the frame after it, and drop this one: present the texture again.
        needs_redraw_ = true;
        glfwPostEmptyEvent();
    }
}

} // namespace

bool install_glfw_platform(std::string &error)
{
    glfwSetErrorCallback(
        [](int code, const char *description) { std::fprintf(stderr, "GLFW error %d: %s\n", code, description); });
    if (glfwInit() != GLFW_TRUE) {
        error = "GLFW could not be initialised (is a display available?)";
        return false;
    }
    slint::platform::set_platform(std::make_unique<GlfwPlatform>());
    return true;
}

} // namespace showcase::platform
