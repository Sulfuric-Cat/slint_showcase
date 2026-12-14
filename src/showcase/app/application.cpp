#include "showcase/app/application.h"

#include "showcase/controllers/input_controller.h"
#include "showcase/controllers/models_controller.h"
#include "showcase/controllers/native_controller.h"
#include "showcase/controllers/playground_controller.h"
#include "showcase/controllers/windows_controller.h"

#if defined(SHOWCASE_HAS_OPENGL)
#    include "showcase/gl/underlay.h"
#endif

#include <algorithm>

namespace showcase {

Application::Application(const core::Options &options, const BackendInfo &backend)
    : window_(ui::AppWindow::create())
{
    models_ = std::make_unique<ModelsController>(window_);
    native_ = std::make_unique<NativeController>(window_, backend.description);
    playground_ = std::make_unique<PlaygroundController>(window_);
    windows_ = std::make_unique<WindowsController>(window_, backend.custom_platform);
    connect_drag_and_drop(window_);
    connect_translations(window_);

    const auto &scene = window_->global<ui::GlScene>();
#if defined(SHOWCASE_HAS_OPENGL)
    if (backend.custom_platform) {
        scene.set_status("The GLFW platform draws Slint with the software renderer, which has no rendering "
                         "notifier. Start with --backend opengl to see the underlay.");
    } else {
        gl::install_underlay(window_);
    }
#else
    scene.set_status("This build has no OpenGL support (configure with -DSHOWCASE_WITH_OPENGL=ON).");
#endif

    window_->on_quit([] { slint::quit_event_loop(); });

    window_->set_current_page(std::clamp(options.page, 0, window_->get_page_count() - 1));
    if (!options.language.empty())
        select_language(window_, options.language);
}

Application::~Application() = default;

void Application::run()
{
    // show() + slint::run_event_loop() + hide()
    window_->run();
}

} // namespace showcase
