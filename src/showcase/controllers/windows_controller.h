#pragma once

#include "app.h"

#include <slint.h>

#include <optional>
#include <vector>

namespace showcase {

/// Implements the globals of examples/windows/: WindowInfo (window geometry),
/// ExtraWindows (more top-level windows and a dialog), TrayControl (the system
/// tray icon) and Snapshot.
class WindowsController
{
public:
    /// `custom_platform` is true when the GLFW platform is active, which has
    /// no system tray integration.
    WindowsController(const slint::ComponentHandle<ui::AppWindow> &app, bool custom_platform);
    ~WindowsController();

    WindowsController(const WindowsController &) = delete;
    WindowsController &operator=(const WindowsController &) = delete;

private:
    void open_tool_window();
    void open_frameless_window();
    void open_dialog();
    void set_tray_visible(bool visible);
    void refresh_info();
    void take_snapshot();

    slint::ComponentWeakHandle<ui::AppWindow> app_;
    // Component handles keep their windows alive.
    std::vector<slint::ComponentHandle<ui::ToolWindow>> tool_windows_;
    std::optional<slint::ComponentHandle<ui::FramelessWindow>> frameless_;
    std::optional<slint::ComponentHandle<ui::ConfirmDialog>> dialog_;
    std::optional<slint::ComponentHandle<ui::TrayIcon>> tray_;
    int tool_window_count_ = 0;
};

} // namespace showcase
