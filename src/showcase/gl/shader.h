#pragma once

#include <glad/gl.h>

#include <string>

namespace showcase::gl {

/// Compiles and links a program from vertex and fragment shader source.
/// Returns 0 and fills `log` with the compiler output when that fails.
/// Needs a current OpenGL context that glad has been loaded for.
[[nodiscard]] GLuint build_program(const char *vertex_source, const char *fragment_source, std::string &log);

} // namespace showcase::gl
