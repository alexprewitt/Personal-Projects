// =============================================================================
// File: Renderer.cpp
// System: Render
// =============================================================================
// This is where entities become pixels. Study RenderScene() to see the full
// path from Scene -> Entity -> Transform -> Model matrix -> Draw call.
// =============================================================================

#include "engine/Render/Renderer.h"

#include "engine/Core/Log.h"
#include "engine/Render/Mesh.h"
#include "engine/Render/Shader.h"
#include "engine/Render/Texture.h"
#include "engine/Scene/Entity.h"
#include "engine/Scene/Scene.h"

#include <glad/gl.h>

namespace engine {

bool Renderer::Initialize(int width, int height) {
    m_width = width;
    m_height = height;
    ConfigureGLState();
    m_initialized = true;
    LE_LOG_INFO("Renderer initialized.");
    return true;
}

void Renderer::Shutdown() {
    m_initialized = false;
}

void Renderer::ConfigureGLState() {
    glViewport(0, 0, m_width, m_height);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
}

void Renderer::BeginFrame() {
    glViewport(0, 0, m_width, m_height);
    glClearColor(m_clearColor.r, m_clearColor.g, m_clearColor.b, m_clearColor.a);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::EndFrame() {
    // === FUTURE UPGRADE: post-processing blit happens here ==================
}

void Renderer::SetClearColor(const glm::vec4& color) {
    m_clearColor = color;
}

void Renderer::Resize(int width, int height) {
    m_width = width;
    m_height = height;
    glViewport(0, 0, m_width, m_height);
}

void Renderer::RenderScene(const Scene& scene, const Camera& camera, Shader& shader) {
    shader.Bind();

    const glm::mat4 view = camera.GetViewMatrix();
    const glm::mat4 projection = camera.GetProjectionMatrix();

    shader.SetMat4("uView", view);
    shader.SetMat4("uProjection", projection);

    // Scene traversal — each active entity with a mesh becomes one draw call.
    for (const Entity* entity : scene.GetEntities()) {
        if (!entity->IsActive() || !entity->HasMesh()) {
            continue;
        }

        const glm::mat4 model = entity->GetTransform().GetModelMatrix();
        shader.SetMat4("uModel", model);

        // Per-object tint (used when no texture, or multiplied with texture)
        shader.SetVec3("uColor", entity->GetColor());
        shader.SetInt("uUseTexture", entity->HasTexture() ? 1 : 0);

        if (entity->HasTexture()) {
            entity->GetTexture()->Bind(0);
            shader.SetInt("uTexture", 0);
        }

        entity->GetMesh()->Draw();
    }

    shader.Unbind();
}

} // namespace engine
