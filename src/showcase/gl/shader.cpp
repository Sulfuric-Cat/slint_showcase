#include "showcase/gl/shader.h"

namespace showcase::gl {

namespace {

GLuint compile(GLenum type, const char *source, std::string &log)
{
    const GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint compiled = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);
    if (compiled == GL_TRUE)
        return shader;

    GLint length = 0;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &length);
    std::string message(static_cast<std::size_t>(length > 0 ? length : 1), '\0');
    glGetShaderInfoLog(shader, static_cast<GLsizei>(message.size()), nullptr, message.data());
    log += type == GL_VERTEX_SHADER ? "vertex shader: " : "fragment shader: ";
    log += message.c_str();
    glDeleteShader(shader);
    return 0;
}

} // namespace

GLuint build_program(const char *vertex_source, const char *fragment_source, std::string &log)
{
    const GLuint vertex = compile(GL_VERTEX_SHADER, vertex_source, log);
    if (vertex == 0)
        return 0;
    const GLuint fragment = compile(GL_FRAGMENT_SHADER, fragment_source, log);
    if (fragment == 0) {
        glDeleteShader(vertex);
        return 0;
    }

    const GLuint program = glCreateProgram();
    glAttachShader(program, vertex);
    glAttachShader(program, fragment);
    glLinkProgram(program);
    // The program keeps what it needs; the shader objects can go.
    glDetachShader(program, vertex);
    glDetachShader(program, fragment);
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    GLint linked = GL_FALSE;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);
    if (linked == GL_TRUE)
        return program;

    GLint length = 0;
    glGetProgramiv(program, GL_INFO_LOG_LENGTH, &length);
    std::string message(static_cast<std::size_t>(length > 0 ? length : 1), '\0');
    glGetProgramInfoLog(program, static_cast<GLsizei>(message.size()), nullptr, message.data());
    log += "link: ";
    log += message.c_str();
    glDeleteProgram(program);
    return 0;
}

} // namespace showcase::gl
