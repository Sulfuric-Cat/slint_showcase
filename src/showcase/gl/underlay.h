#pragma once

#include "app.h"

#include <slint.h>

namespace showcase::gl {

/// Installs a rendering notifier on the application window that draws an
/// animated OpenGL scene underneath examples/opengl/underlay.slint, which it
/// talks to through the GlScene global.
///
/// The scene only shows when the window is rendered by one of Slint's OpenGL
/// renderers with a desktop OpenGL 3.3 context (`--backend opengl`). In every
/// other case the page explains why it is unavailable.
void install_underlay(const slint::ComponentHandle<ui::AppWindow> &app);

} // namespace showcase::gl
