#include "showcase/gl/underlay.h"

#include "showcase/gl/shader.h"

#include <glad/gl.h>

#include <algorithm>
#include <chrono>
#include <cmath>
#include <memory>
#include <string>
#include <string_view>

namespace showcase::gl {

namespace {

// A single triangle that covers the viewport; no vertex buffers needed.
constexpr const char *vertex_shader = R"(#version 330 core
void main()
{
    vec2 corner = vec2(float((gl_VertexID << 1) & 2), float(gl_VertexID & 2));
    gl_Position = vec4(corner * 2.0 - 1.0, 0.0, 1.0);
}
)";

// Metaballs: every blob adds to a field; the surface is where the field passes 1.
constexpr const char *fragment_shader = R"(#version 330 core
uniform vec4 u_rect;   // x, y, width, height of the scene in window pixels
uniform float u_time;
uniform vec3 u_tint;
uniform int u_blobs;
out vec4 color;

void main()
{
    vec2 uv = (gl_FragCoord.xy - u_rect.xy) / u_rect.zw;
    float aspect = u_rect.z / u_rect.w;
    vec2 p = (uv - 0.5) * vec2(aspect, 1.0);

    float field = 0.0;
    for (int i = 0; i < u_blobs; ++i) {
        float n = float(i);
        vec2 center = vec2(0.42 * aspect * sin(u_time * (0.50 + 0.13 * n) + n * 1.7),
                           0.36 * cos(u_time * (0.40 + 0.11 * n) + n * 2.3));
        vec2 d = p - center;
        field += 0.012 / max(dot(d, d), 0.0001);
    }

    vec3 background = mix(vec3(0.03, 0.04, 0.08), vec3(0.08, 0.09, 0.17), uv.y);
    vec3 glow = u_tint * clamp(field * 0.45, 0.0, 1.0);
    vec3 surface = mix(u_tint, vec3(1.0), 0.45 * clamp(field - 1.0, 0.0, 1.0));
    color = vec4(mix(background + glow * 0.6, surface, smoothstep(0.95, 1.05, field)), 1.0);
}
)";

struct SceneFrame
{
    // Lower left corner and size, in framebuffer pixels (OpenGL's y axis points up).
    int x = 0, y = 0, width = 0, height = 0;
    float time = 0.0f;
    float red = 0.0f, green = 0.0f, blue = 0.0f;
    int blobs = 1;
};

class Scene
{
public:
    /// Loads OpenGL for the current context and builds the shader program.
    bool setup(std::string &status)
    {
        // Slint hands the notifier a current context but no "get proc address"
        // function, so glad's own loader looks the functions up.
        const int version = gladLoaderLoadGL();
        if (version == 0) {
            status = "glad could not load OpenGL for the renderer's context.";
            return false;
        }

        const auto *version_string = reinterpret_cast<const char *>(glGetString(GL_VERSION));
        const std::string_view description = version_string ? version_string : "unknown";
        if (description.starts_with("OpenGL ES")) {
            status = "The renderer uses an OpenGL ES context (" + std::string(description)
                    + "). Start with --backend opengl for a desktop OpenGL context.";
            return false;
        }
        if (GLAD_VERSION_MAJOR(version) < 3 || (GLAD_VERSION_MAJOR(version) == 3 && GLAD_VERSION_MINOR(version) < 3)) {
            status = "OpenGL 3.3 is needed, the context provides " + std::string(description) + ".";
            return false;
        }

        std::string log;
        program_ = build_program(vertex_shader, fragment_shader, log);
        if (program_ == 0) {
            status = "The shaders did not compile: " + log;
            return false;
        }
        rect_location_ = glGetUniformLocation(program_, "u_rect");
        time_location_ = glGetUniformLocation(program_, "u_time");
        tint_location_ = glGetUniformLocation(program_, "u_tint");
        blobs_location_ = glGetUniformLocation(program_, "u_blobs");
        glGenVertexArrays(1, &vertex_array_);

        const auto *renderer = reinterpret_cast<const char *>(glGetString(GL_RENDERER));
        status = "OpenGL " + std::string(description) + " on " + (renderer ? renderer : "an unknown renderer");
        return true;
    }

    void render(const SceneFrame &frame)
    {
        if (program_ == 0 || frame.width <= 0 || frame.height <= 0)
            return;

        // Slint's renderer shares this context: remember the state touched here
        // and put it back afterwards.
        GLint viewport[4] = {};
        GLint scissor_box[4] = {};
        GLint previous_program = 0;
        GLint previous_vertex_array = 0;
        GLboolean color_mask[4] = {};
        glGetIntegerv(GL_VIEWPORT, viewport);
        glGetIntegerv(GL_SCISSOR_BOX, scissor_box);
        glGetIntegerv(GL_CURRENT_PROGRAM, &previous_program);
        glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &previous_vertex_array);
        glGetBooleanv(GL_COLOR_WRITEMASK, color_mask);
        const GLboolean had_scissor = glIsEnabled(GL_SCISSOR_TEST);
        const GLboolean had_blend = glIsEnabled(GL_BLEND);
        const GLboolean had_stencil = glIsEnabled(GL_STENCIL_TEST);
        const GLboolean had_depth = glIsEnabled(GL_DEPTH_TEST);
        const GLboolean had_cull = glIsEnabled(GL_CULL_FACE);

        glViewport(frame.x, frame.y, frame.width, frame.height);
        glEnable(GL_SCISSOR_TEST);
        glScissor(frame.x, frame.y, frame.width, frame.height);
        glDisable(GL_BLEND);
        glDisable(GL_STENCIL_TEST);
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_CULL_FACE);
        glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);

        glUseProgram(program_);
        glUniform4f(rect_location_, static_cast<float>(frame.x), static_cast<float>(frame.y),
                    static_cast<float>(frame.width), static_cast<float>(frame.height));
        glUniform1f(time_location_, frame.time);
        glUniform3f(tint_location_, frame.red, frame.green, frame.blue);
        glUniform1i(blobs_location_, frame.blobs);
        glBindVertexArray(vertex_array_);
        glDrawArrays(GL_TRIANGLES, 0, 3);

        glBindVertexArray(static_cast<GLuint>(previous_vertex_array));
        glUseProgram(static_cast<GLuint>(previous_program));
        glColorMask(color_mask[0], color_mask[1], color_mask[2], color_mask[3]);
        set_enabled(GL_CULL_FACE, had_cull);
        set_enabled(GL_DEPTH_TEST, had_depth);
        set_enabled(GL_STENCIL_TEST, had_stencil);
        set_enabled(GL_BLEND, had_blend);
        set_enabled(GL_SCISSOR_TEST, had_scissor);
        glScissor(scissor_box[0], scissor_box[1], scissor_box[2], scissor_box[3]);
        glViewport(viewport[0], viewport[1], viewport[2], viewport[3]);
    }

    void teardown()
    {
        if (program_ != 0) {
            glDeleteProgram(program_);
            glDeleteVertexArrays(1, &vertex_array_);
        }
        program_ = 0;
        vertex_array_ = 0;
    }

private:
    static void set_enabled(GLenum capability, GLboolean enabled)
    {
        if (enabled)
            glEnable(capability);
        else
            glDisable(capability);
    }

    GLuint program_ = 0;
    GLuint vertex_array_ = 0;
    GLint rect_location_ = -1;
    GLint time_location_ = -1;
    GLint tint_location_ = -1;
    GLint blobs_location_ = -1;
};

// Everything the notifier keeps between frames.
struct UnderlayState
{
    Scene scene;
    bool ready = false;
    std::chrono::steady_clock::time_point last_frame = std::chrono::steady_clock::now();
    // Advances with the speed slider, so changing the speed never makes the scene jump.
    double scene_time = 0.0;
    int frames = 0;
};

void report(const slint::ComponentWeakHandle<ui::AppWindow> &weak, bool supported, std::string status)
{
    // Properties are changed from the event loop rather than from inside the
    // renderer's callback, where the scene is being traversed.
    slint::invoke_from_event_loop([weak, supported, status = std::move(status)] {
        if (auto app = weak.lock()) {
            const auto &scene = (*app)->global<ui::GlScene>();
            scene.set_supported(supported);
            scene.set_status(slint::SharedString(status));
        }
    });
}

} // namespace

void install_underlay(const slint::ComponentHandle<ui::AppWindow> &app)
{
    auto state = std::make_shared<UnderlayState>();
    const slint::ComponentWeakHandle<ui::AppWindow> weak(app);

    const auto error = app->window().set_rendering_notifier(
            [state, weak](slint::RenderingState rendering_state, slint::GraphicsAPI graphics_api) {
                switch (rendering_state) {
                case slint::RenderingState::RenderingSetup: {
                    std::string status;
                    if (graphics_api == slint::GraphicsAPI::OpenGL) {
                        state->ready = state->scene.setup(status);
                    } else if (graphics_api == slint::GraphicsAPI::OpenGLES) {
                        status = "The renderer uses OpenGL ES. Start with --backend opengl for a desktop OpenGL context.";
                    } else {
                        status = "The active renderer does not expose OpenGL. Start with --backend opengl.";
                    }
                    report(weak, state->ready, std::move(status));
                    break;
                }
                case slint::RenderingState::BeforeRendering: {
                    const auto now = std::chrono::steady_clock::now();
                    const std::chrono::duration<double> elapsed = now - state->last_frame;
                    state->last_frame = now;

                    auto window_handle = weak.lock();
                    if (!state->ready || !window_handle || !(*window_handle)->get_opengl_page_visible())
                        break;

                    const auto &scene = (*window_handle)->global<ui::GlScene>();
                    const bool paused = scene.get_paused();
                    if (!paused)
                        state->scene_time += std::min(elapsed.count(), 0.1) * scene.get_speed();

                    // Slint's logical, top-left based coordinates -> framebuffer pixels, y up.
                    const slint::Window &window = (*window_handle)->window();
                    const float scale = window.scale_factor();
                    const auto framebuffer = window.size();
                    SceneFrame frame;
                    frame.x = static_cast<int>(std::lround(scene.get_area_x() * scale));
                    frame.width = static_cast<int>(std::lround(scene.get_area_width() * scale));
                    frame.height = static_cast<int>(std::lround(scene.get_area_height() * scale));
                    frame.y = static_cast<int>(framebuffer.height)
                            - static_cast<int>(std::lround(scene.get_area_y() * scale)) - frame.height;
                    frame.time = static_cast<float>(state->scene_time);
                    const slint::Color tint = scene.get_tint();
                    frame.red = static_cast<float>(tint.red()) / 255.0f;
                    frame.green = static_cast<float>(tint.green()) / 255.0f;
                    frame.blue = static_cast<float>(tint.blue()) / 255.0f;
                    frame.blobs = std::clamp(scene.get_blobs(), 1, 8);
                    state->scene.render(frame);

                    ++state->frames;
                    if (!paused) {
                        // Keep animating: ask for another frame.
                        window.request_redraw();
                        if (state->frames % 30 == 0) {
                            slint::invoke_from_event_loop([weak, frames = state->frames] {
                                if (auto locked = weak.lock())
                                    (*locked)->global<ui::GlScene>().set_frames(frames);
                            });
                        }
                    }
                    break;
                }
                case slint::RenderingState::AfterRendering:
                    break;
                case slint::RenderingState::RenderingTeardown:
                    state->scene.teardown();
                    state->ready = false;
                    break;
                }
            });

    if (error) {
        const auto &scene = app->global<ui::GlScene>();
        scene.set_supported(false);
        scene.set_status(*error == slint::SetRenderingNotifierError::Unsupported
                                 ? "The active renderer has no rendering notifier (the software renderer, for "
                                   "example). Start with --backend opengl."
                                 : "A rendering notifier is already installed on this window.");
    }
}

} // namespace showcase::gl
