#include "showcase/platform/gl_probe.h"

#include <GLFW/glfw3.h>

namespace showcase::platform {

bool desktop_opengl_available(int major, int minor)
{
    // Failing is an expected outcome here: keep GLFW quiet about it.
    const GLFWerrorfun previous = glfwSetErrorCallback([](int, const char *) {});

#if defined(__APPLE__)
    // Leave the application's menu bar and working directory to the real backend.
    glfwInitHint(GLFW_COCOA_CHDIR_RESOURCES, GLFW_FALSE);
    glfwInitHint(GLFW_COCOA_MENUBAR, GLFW_FALSE);
#endif

    bool available = false;
    if (glfwInit() == GLFW_TRUE) {
        glfwDefaultWindowHints();
        glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
        glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_API);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, major);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, minor);
        if (major > 3 || (major == 3 && minor >= 2)) {
            glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
            glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
        }
        if (GLFWwindow *window = glfwCreateWindow(16, 16, "OpenGL probe", nullptr, nullptr)) {
            available = true;
            glfwDestroyWindow(window);
        }
        glfwTerminate();
    }

    glfwSetErrorCallback(previous);
    return available;
}

} // namespace showcase::platform
