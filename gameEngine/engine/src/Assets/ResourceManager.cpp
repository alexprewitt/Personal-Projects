// =============================================================================
// File: ResourceManager.cpp
// System: Assets
// =============================================================================
// All disk -> GPU loading should funnel through here. Do not scatter stbi_load
// or shader file reads across the codebase.
// =============================================================================

#include "engine/Assets/ResourceManager.h"

#include "engine/Core/Log.h"

namespace engine {

ResourceManager::ResourceManager() {
#ifdef LEARNENGINE_ASSETS_DIR
    m_assetRoot = LEARNENGINE_ASSETS_DIR;
#else
    m_assetRoot = "assets";
#endif

    // Normalize trailing slash for simple concatenation
    if (!m_assetRoot.empty() && m_assetRoot.back() != '/' && m_assetRoot.back() != '\\') {
        m_assetRoot += '/';
    }

    LE_LOG_INFO("Asset root: " + m_assetRoot);
}

std::string ResourceManager::ResolvePath(const std::string& relativePath) const {
    return m_assetRoot + relativePath;
}

std::shared_ptr<Shader> ResourceManager::LoadShader(const std::string& name,
                                                    const std::string& vertexRelPath,
                                                    const std::string& fragmentRelPath) {
    if (m_shaders.find(name) != m_shaders.end()) {
        return m_shaders[name];
    }

    auto shader = std::make_shared<Shader>();
    const std::string vertPath = ResolvePath(vertexRelPath);
    const std::string fragPath = ResolvePath(fragmentRelPath);

    if (!shader->LoadFromFiles(vertPath, fragPath)) {
        LE_LOG_ERROR("ResourceManager failed to load shader: " + name);
        return nullptr;
    }

    m_shaders[name] = shader;
    return shader;
}

std::shared_ptr<Texture> ResourceManager::CreateCheckerboardTexture(const std::string& name,
                                                                    int size,
                                                                    int cells) {
    if (m_textures.find(name) != m_textures.end()) {
        return m_textures[name];
    }

    auto texture = std::make_shared<Texture>();
    unsigned char light[3] = {220, 220, 230};
    unsigned char dark[3] = {80, 90, 110};

    if (!texture->CreateCheckerboard(size, cells, light, dark)) {
        return nullptr;
    }

    m_textures[name] = texture;
    return texture;
}

std::shared_ptr<Texture> ResourceManager::LoadTexture(const std::string& name,
                                                      const std::string& relativePath) {
    if (m_textures.find(name) != m_textures.end()) {
        return m_textures[name];
    }

    auto texture = std::make_shared<Texture>();
    if (!texture->LoadFromFile(ResolvePath(relativePath))) {
        LE_LOG_ERROR("ResourceManager failed to load texture: " + name);
        return nullptr;
    }

    m_textures[name] = texture;
    return texture;
}

std::shared_ptr<Mesh> ResourceManager::GetMesh(const std::string& name) {
    if (m_meshes.find(name) != m_meshes.end()) {
        return m_meshes[name];
    }

    std::shared_ptr<Mesh> mesh;

    // === SAFE TO EXPAND: register named procedural meshes here ===============
    if (name == "cube") {
        mesh = std::make_shared<Mesh>(Mesh::CreateCube(1.0f));
    } else if (name == "plane") {
        mesh = std::make_shared<Mesh>(Mesh::CreatePlane(20.0f, 20.0f, 1));
    } else if (name == "grid") {
        mesh = std::make_shared<Mesh>(Mesh::CreateGrid(20, 1.0f));
    } else {
        LE_LOG_ERROR("Unknown mesh name: " + name);
        return nullptr;
    }

    m_meshes[name] = mesh;
    return mesh;
}

std::shared_ptr<Shader> ResourceManager::GetShader(const std::string& name) const {
    const auto it = m_shaders.find(name);
    return it != m_shaders.end() ? it->second : nullptr;
}

std::shared_ptr<Texture> ResourceManager::GetTexture(const std::string& name) const {
    const auto it = m_textures.find(name);
    return it != m_textures.end() ? it->second : nullptr;
}

} // namespace engine
