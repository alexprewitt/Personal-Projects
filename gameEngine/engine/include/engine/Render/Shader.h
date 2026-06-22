#pragma once

// =============================================================================
// File: Shader.h
// System: Render
// =============================================================================
// Loads, compiles, and links GLSL vertex/fragment shader pairs from disk.
// Provides typed uniform setters — the bridge between C++ and GPU shader code.
//
// When to edit: Add geometry/tessellation stages, uniform buffer objects, or
// hot-reload for live shader editing.
// === FUTURE UPGRADE: material system builds on top of Shader ================
// =============================================================================

#include <glm/glm.hpp>
#include <string>
#include <unordered_map>

namespace engine {

class Shader {
public:
    Shader() = default;
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    bool LoadFromFiles(const std::string& vertexPath, const std::string& fragmentPath);

    void Bind() const;
    void Unbind() const;

    void SetBool(const std::string& name, bool value) const;
    void SetInt(const std::string& name, int value) const;
    void SetFloat(const std::string& name, float value) const;
    void SetVec3(const std::string& name, const glm::vec3& value) const;
    void SetMat4(const std::string& name, const glm::mat4& value) const;

    unsigned int GetProgramId() const { return m_programId; }
    bool IsValid() const { return m_programId != 0; }

private:
    bool CompileStage(unsigned int type, const std::string& source, const std::string& pathForLog);
    int GetUniformLocation(const std::string& name) const;

    unsigned int m_programId = 0;
    mutable std::unordered_map<std::string, int> m_uniformCache;
};

} // namespace engine
