#pragma once

namespace showcase::platform {

/// True when this machine can create a desktop OpenGL context of at least the
/// given version. Creates (and destroys) a hidden GLFW window to find out.
///
/// `slint::select_backend()` stops the program when its requirements cannot be
/// met, so the application asks here first.
[[nodiscard]] bool desktop_opengl_available(int major, int minor);

} // namespace showcase::platform
