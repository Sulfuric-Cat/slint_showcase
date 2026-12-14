#pragma once

#include <string>

namespace showcase::platform {

/// Makes GLFW the windowing system of this process by registering a custom
/// `slint::platform::Platform`.
///
/// Every Slint window then lives in a GLFW window: Slint's software renderer
/// draws the scene into a pixel buffer, which is shown with a textured quad
/// through OpenGL (loaded with glad). Input, clipboard, timers and the event
/// loop are bridged to GLFW.
///
/// Must be called before the first component is created. Returns false and
/// describes the problem in `error` when GLFW cannot be initialised.
[[nodiscard]] bool install_glfw_platform(std::string &error);

} // namespace showcase::platform
