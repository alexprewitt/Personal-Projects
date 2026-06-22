// =============================================================================
// File: Shader.cpp
// System: Render
// =============================================================================
// Shader compile/link with detailed error logging — read stderr output when
// shaders fail; the full driver info log is printed on compile/link failure.
// =============================================================================

#include "engine/Render/Shader.h"

#include "engine/Core/Log.h"

#include <glad/gl.h>

#include <fstream>
#include <sstream>

namespace engine {

Shader::~Shader() {
    if (m_programId != 0) {
        glDeleteProgram(m_programId);
        m_programId = 0;
    }
}

static std::string ReadTextFile(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        LE_LOG_ERROR("Shader file not found: " + path);
        return {};
    }

    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

bool Shader::LoadFromFiles(const std::string& vertexPath, const std::string& fragmentPath) {
    const std::string vertexSource = ReadTextFile(vertexPath);
    const std::string fragmentSource = ReadTextFile(fragmentPath);

    if (vertexSource.empty() || fragmentSource.empty()) {
        return false;
    }

    const unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    if (!CompileStage(vertexShader, vertexSource, vertexPath)) {
        glDeleteShader(vertexShader);
        return false;
    }

    const unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    if (!CompileStage(fragmentShader, fragmentSource, fragmentPath)) {
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        return false;
    }

    m_programId = glCreateProgram();
    glAttachShader(m_programId, vertexShader);
    glAttachShader(m_programId, fragmentShader);
    glLinkProgram(m_programId);

    int success = 0;
    glGetProgramiv(m_programId, GL_LINK_STATUS, &success);
    if (!success) {
        char infoLog[1024];
        glGetProgramInfoLog(m_programId, sizeof(infoLog), nullptr, infoLog);
        LE_LOG_ERROR("Shader link failed (" + vertexPath + ", " + fragmentPath + "):\n" + infoLog);
        glDeleteProgram(m_programId);
        m_programId = 0;
    } else {
        LE_LOG_INFO("Shader linked: " + vertexPath + " + " + fragmentPath);
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return m_programId != 0;
}

bool Shader::CompileStage(unsigned int type, const std::string& source, const std::string& pathForLog) {
    const char* src = source.c_str();
    glShaderSource(type, 1, &src, nullptr);
    glCompileShader(type);

    int success = 0;
    glGetShaderiv(type, GL_COMPILE_STATUS, &success);
    if (!success) {
        char infoLog[1024];
        glGetShaderInfoLog(type, sizeof(infoLog), nullptr, infoLog);
        LE_LOG_ERROR("Shader compile failed (" + pathForLog + "):\n" + infoLog);
        return false;
    }

    return true;
}

void Shader::Bind() const {
    glUseProgram(m_programId);
}

void Shader::Unbind() const {
    glUseProgram(0);
}

int Shader::GetUniformLocation(const std::string& name) const {
    if (m_uniformCache.find(name) != m_uniformCache.end()) {
        return m_uniformCache[name];
    }

    const int location = glGetUniformLocation(m_programId, name.c_str());
    m_uniformCache[name] = location;
    return location;
}

void Shader::SetBool(const std::string& name, bool value) const {
    glUniform1i(GetUniformLocation(name), value ? 1 : 0);
}

void Shader::SetInt(const std::string& name, int value) const {
    glUniform1i(GetUniformLocation(name), value);
}

void Shader::SetFloat(const std::string& name, float value) const {
    glUniform1f(GetUniformLocation(name), value);
}

void Shader::SetVec3(const std::string& name, const glm::vec3& value) const {
    glUniform3fv(GetUniformLocation(name), 1, &value[0]);
}

void Shader::SetMat4(const std::string& name, const glm::mat4& value) const {
    glUniformMatrix4fv(GetUniformLocation(name), 1, GL_FALSE, &value[0][0]);
}

} // namespace engine
