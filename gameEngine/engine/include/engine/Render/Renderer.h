#pragma once

// =============================================================================
// File: Renderer.h
// System: Render
// =============================================================================
// Central render module: frame setup, scene traversal, draw calls.
// Game code calls RenderScene(scene, camera) each frame from OnRender().
//
// Pipeline per frame:
//   BeginFrame (clear) -> RenderScene (for each entity: set uniforms, draw mesh)
//
// When to edit: Add render passes, depth prepass, sorting, or batching.
// === FUTURE UPGRADE: lighting pass plugs in before/after main pass ==========
// =============================================================================

#include "engine/Render/Camera.h"

#include <glm/glm.hpp>

namespace engine {

class Scene;
class Shader;

class Renderer {
public:
    Renderer() = default;
    ~Renderer() = default;

    bool Initialize(int width, int height);
    void Shutdown();

    void BeginFrame();
    void EndFrame();

    void SetClearColor(const glm::vec4& color);
    void Resize(int width, int height);

    // Main scene draw entry point
    void RenderScene(const Scene& scene, const Camera& camera, Shader& shader);

private:
    void ConfigureGLState();

    glm::vec4 m_clearColor{0.12f, 0.14f, 0.18f, 1.0f};
    int m_width = 1280;
    int m_height = 720;
    bool m_initialized = false;
};

} // namespace engine
