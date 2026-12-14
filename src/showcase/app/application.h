#pragma once

#include "app.h"
#include "showcase/app/backend.h"
#include "showcase/core/options.h"

#include <slint.h>

#include <memory>

namespace showcase {

class ModelsController;
class NativeController;
class PlaygroundController;
class WindowsController;

/// The application: the main window plus the controllers that implement the
/// globals its pages use.
class Application
{
public:
    /// The backend must already be selected (see select_backend()).
    Application(const core::Options &options, const BackendInfo &backend);
    ~Application();

    Application(const Application &) = delete;
    Application &operator=(const Application &) = delete;

    /// Shows the window and runs the event loop until the application quits.
    void run();

    /// A handle to the main window; handles are cheap, shared references.
    [[nodiscard]] slint::ComponentHandle<ui::AppWindow> window() const { return window_; }

private:
    // Declared first, destroyed last: the controllers refer to the window.
    slint::ComponentHandle<ui::AppWindow> window_;
    std::unique_ptr<ModelsController> models_;
    std::unique_ptr<NativeController> native_;
    std::unique_ptr<PlaygroundController> playground_;
    std::unique_ptr<WindowsController> windows_;
};

} // namespace showcase
