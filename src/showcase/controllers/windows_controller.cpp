#include "showcase/controllers/windows_controller.h"

#include <algorithm>
#include <array>
#include <cstdio>

namespace showcase {

WindowsController::WindowsController(const slint::ComponentHandle<ui::AppWindow> &app, bool custom_platform)
    : app_(app)
{
    const auto &control = app->global<ui::WindowControl>();

#if defined(SHOWCASE_SLINT_HAS_SYSTEM_TRAY)
    control.set_tray_supported(!custom_platform);
#else
    (void)custom_platform;
    control.set_tray_supported(false);
#endif

    control.on_open_tool_window([this] { open_tool_window(); });
    control.on_open_frameless_window([this] { open_frameless_window(); });
    control.on_open_dialog([this] { open_dialog(); });
    control.on_set_tray_visible([this](bool visible) { set_tray_visible(visible); });
    control.on_refresh_info([this] { refresh_info(); });
    control.on_take_snapshot([this] { take_snapshot(); });
    control.on_resize_to([this](int width, int height) {
        if (const auto locked = app_.lock()) {
            // LogicalSize is in the window's own, scale independent pixels.
            (*locked)->window().set_size(
                    slint::LogicalSize({ static_cast<float>(width), static_cast<float>(height) }));
            refresh_info();
        }
    });

    // Closing the main window with the title bar's button: the default response
    // hides it, which ends the event loop once no window (or tray icon) is left.
    app->window().on_close_requested([] { return slint::CloseRequestResponse::HideWindow; });
}

WindowsController::~WindowsController()
{
    for (auto &window : tool_windows_)
        window->hide();
    if (frameless_)
        (*frameless_)->hide();
    if (dialog_)
        (*dialog_)->hide();
    if (tray_)
        (*tray_)->hide();
}

void WindowsController::open_tool_window()
{
    // Forget the windows the user has closed in the meantime.
    std::erase_if(tool_windows_, [](const auto &window) { return !window->window().is_visible(); });

    auto window = ui::ToolWindow::create();
    window->set_number(++tool_window_count_);
    // A weak handle: the window's own callback must not keep the window alive.
    window->on_close_me([weak = slint::ComponentWeakHandle<ui::ToolWindow>(window)] {
        if (auto locked = weak.lock())
            (*locked)->hide();
    });
    window->show();
    tool_windows_.push_back(std::move(window));
}

void WindowsController::open_frameless_window()
{
    if (!frameless_) {
        frameless_ = ui::FramelessWindow::create();
        (*frameless_)->on_close_me([weak = slint::ComponentWeakHandle<ui::FramelessWindow>(*frameless_)] {
            if (auto locked = weak.lock())
                (*locked)->hide();
        });
    }
    (*frameless_)->show();
}

void WindowsController::open_dialog()
{
    if (!dialog_) {
        dialog_ = ui::ConfirmDialog::create();
        const slint::ComponentWeakHandle<ui::ConfirmDialog> dialog(*dialog_);
        const auto finish = [app = app_, dialog](const char *result, bool close) {
            if (const auto locked = app.lock())
                (*locked)->global<ui::WindowControl>().set_dialog_result(result);
            if (close) {
                if (auto locked = dialog.lock())
                    (*locked)->hide();
            }
        };
        // Generated for the StandardButtons of the Dialog.
        (*dialog_)->on_ok_clicked([finish] { finish("OK", true); });
        (*dialog_)->on_cancel_clicked([finish] { finish("Cancel", true); });
        (*dialog_)->on_details_clicked([finish] { finish("Details (dialog still open)", false); });
    }
    if (const auto locked = app_.lock())
        (*locked)->global<ui::WindowControl>().set_dialog_result("open");
    (*dialog_)->show();
}

void WindowsController::set_tray_visible(bool visible)
{
    if (!visible) {
        if (tray_)
            (*tray_)->hide();
        return;
    }

    if (!tray_) {
        // A SystemTrayIcon is a top-level component of its own, without a window.
        tray_ = ui::TrayIcon::create();
        (*tray_)->on_toggle_window([app = app_] {
            if (auto locked = app.lock()) {
                const slint::Window &window = (*locked)->window();
                if (window.is_visible())
                    (*locked)->hide();
                else
                    (*locked)->show();
                (*locked)->global<ui::WindowControl>().set_tray_event("the tray icon toggled the window");
            }
        });
        (*tray_)->on_quit([] { slint::quit_event_loop(); });
    }
    (*tray_)->show();
    if (const auto locked = app_.lock()) {
        (*locked)->global<ui::WindowControl>().set_tray_event(
                "tray icon shown (needs a StatusNotifierItem host on Linux)");
    }
}

void WindowsController::refresh_info()
{
    const auto locked = app_.lock();
    if (!locked)
        return;
    const slint::Window &window = (*locked)->window();
    const slint::PhysicalSize size = window.size();
    const slint::PhysicalPosition position = window.position();
    std::array<char, 200> text {};
    std::snprintf(text.data(), text.size(), "%u x %u physical px at (%d, %d), scale factor %.2f%s%s%s", size.width,
                  size.height, position.x, position.y, static_cast<double>(window.scale_factor()),
                  window.is_fullscreen() ? ", full screen" : "", window.is_maximized() ? ", maximized" : "",
                  window.is_minimized() ? ", minimized" : "");
    (*locked)->global<ui::WindowControl>().set_info(text.data());
}

void WindowsController::take_snapshot()
{
    const auto locked = app_.lock();
    if (!locked)
        return;
    // Renders the window's current contents into an RGBA pixel buffer.
    if (const auto pixels = (*locked)->window().take_snapshot())
        (*locked)->global<ui::WindowControl>().set_snapshot(slint::Image(*pixels));
}

} // namespace showcase
