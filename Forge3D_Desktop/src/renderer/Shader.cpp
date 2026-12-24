#include "renderer/Shader.hpp"
#include <glad/gl.h>
#include <iostream>

namespace forge {
static unsigned int compile(GLenum type, const char* source) {
    unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);
    int ok = 0; glGetShaderiv(shader, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        char log[1024]; glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        std::cerr << "[Shader] " << log << '\n';
    }
    return shader;
}
Shader::Shader(const char* vs, const char* fs) {
    unsigned int vertex = compile(GL_VERTEX_SHADER, vs);
    unsigned int fragment = compile(GL_FRAGMENT_SHADER, fs);
    m_program = glCreateProgram();
    glAttachShader(m_program, vertex); glAttachShader(m_program, fragment);
    glLinkProgram(m_program);
    int ok = 0; glGetProgramiv(m_program, GL_LINK_STATUS, &ok);
    if (!ok) {
        char log[1024]; glGetProgramInfoLog(m_program, sizeof(log), nullptr, log);
        std::cerr << "[Shader link] " << log << '\n';
    }
    glDeleteShader(vertex); glDeleteShader(fragment);
}
Shader::~Shader() { if (m_program) glDeleteProgram(m_program); }
void Shader::use() const { glUseProgram(m_program); }
void Shader::setMat4(const char* n, const glm::mat4& v) const {
    glUniformMatrix4fv(glGetUniformLocation(m_program, n), 1, GL_FALSE, &v[0][0]);
}
void Shader::setVec3(const char* n, const glm::vec3& v) const {
    glUniform3fv(glGetUniformLocation(m_program, n), 1, &v[0]);
}
void Shader::setFloat(const char* n, float v) const { glUniform1f(glGetUniformLocation(m_program, n), v); }
}
