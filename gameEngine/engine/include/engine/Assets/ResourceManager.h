#pragma once

// =============================================================================
// File: ResourceManager.h
// System: Assets
// =============================================================================
// Central cache for shaders, textures, and (later) meshes/models.
// Load once via Get-or-Load pattern; avoids duplicating GPU resources.
//
// Asset root defaults to LEARNENGINE_ASSETS_DIR (set by CMake at compile time).
//
// When to edit: Add mesh caching, async loading, or hot-reload watchers.
// === FUTURE UPGRADE: model loading pipeline can attach here =================
// =============================================================================

#include "engine/Render/Mesh.h"
#include "engine/Render/Shader.h"
#include "engine/Render/Texture.h"

#include <memory>
#include <string>
#include <unordered_map>

namespace engine {

class ResourceManager {
public:
    ResourceManager();

    std::string ResolvePath(const std::string& relativePath) const;

    std::shared_ptr<Shader> LoadShader(const std::string& name,
                                       const std::string& vertexRelPath,
                                       const std::string& fragmentRelPath);

    std::shared_ptr<Texture> LoadTexture(const std::string& name,
                                         const std::string& relativePath);

    std::shared_ptr<Texture> CreateCheckerboardTexture(const std::string& name,
                                                       int size = 256,
                                                       int cells = 8);

    // Mesh factory helpers — procedural geometry cached by name
    std::shared_ptr<Mesh> GetMesh(const std::string& name);

    std::shared_ptr<Shader> GetShader(const std::string& name) const;
    std::shared_ptr<Texture> GetTexture(const std::string& name) const;

private:
    std::string m_assetRoot;

    std::unordered_map<std::string, std::shared_ptr<Shader>> m_shaders;
    std::unordered_map<std::string, std::shared_ptr<Texture>> m_textures;
    std::unordered_map<std::string, std::shared_ptr<Mesh>> m_meshes;
};

} // namespace engine
