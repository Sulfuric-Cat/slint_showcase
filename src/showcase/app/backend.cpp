#include "showcase/app/backend.h"

#include <slint.h>

#include <cstdlib>

#if defined(SHOWCASE_HAS_GLFW)
#    include "showcase/platform/gl_probe.h"
#    include "showcase/platform/glfw_platform.h"
#endif

namespace showcase {

namespace {

// The OpenGL underlay's shaders are written for desktop OpenGL 3.3 core.
constexpr int opengl_major = 3;
constexpr int opengl_minor = 3;

BackendInfo use_opengl()
{
    // Aborts with a message when no OpenGL renderer can provide this.
    slint::select_backend({ .graphics_api = slint::GraphicsAPI::OpenGL,
                            .min_opengl_version = { { opengl_major, opengl_minor } } });
    return BackendInfo { .description = "Slint backend with an OpenGL 3.3 renderer", .custom_platform = false };
}

bool environment_selects_backend()
{
    const char *value = std::getenv("SLINT_BACKEND");
    return value != nullptr && *value != '\0';
}

} // namespace

std::optional<BackendInfo> select_backend(core::BackendChoice choice, std::string &error)
{
    switch (choice) {
    case core::BackendChoice::Default:
        return BackendInfo { .description = "Slint default", .custom_platform = false };

    case core::BackendChoice::OpenGL:
        return use_opengl();

    case core::BackendChoice::Software:
        slint::select_backend({ .renderer = "software" });
        return BackendInfo { .description = "Slint backend with the software renderer", .custom_platform = false };

    case core::BackendChoice::Glfw:
#if defined(SHOWCASE_HAS_GLFW)
        if (!platform::install_glfw_platform(error))
            return std::nullopt;
        return BackendInfo { .description = "Custom platform: GLFW window, Slint software renderer, OpenGL present",
                             .custom_platform = true };
#else
        error = "this build has no GLFW platform (configure with -DSHOWCASE_WITH_GLFW=ON)";
        return std::nullopt;
#endif

    case core::BackendChoice::Auto:
        // An explicit SLINT_BACKEND wins; requiring OpenGL on top of it could conflict.
        if (environment_selects_backend())
            return BackendInfo { .description = "Slint default (SLINT_BACKEND is set)", .custom_platform = false };
#if defined(SHOWCASE_HAS_GLFW) && defined(SHOWCASE_HAS_OPENGL) && !defined(__APPLE__)
        // Requiring OpenGL would stop the program on machines without it, so look first.
        if (platform::desktop_opengl_available(opengl_major, opengl_minor))
            return use_opengl();
        return BackendInfo { .description = "Slint default (no desktop OpenGL 3.3 found)", .custom_platform = false };
#else
        return BackendInfo { .description = "Slint default", .custom_platform = false };
#endif
    }

    error = "unknown backend";
    return std::nullopt;
}

} // namespace showcase
