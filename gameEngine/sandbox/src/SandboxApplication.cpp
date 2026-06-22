// =============================================================================
// File: SandboxApplication.cpp
// System: Game / Sandbox
// =============================================================================
// Consumes the engine: loads assets, builds scene, drives camera with input.
// === MODIFY HERE to change sandbox camera movement ===
// =============================================================================

#include "sandbox/SandboxApplication.h"
#include "sandbox/SandboxScene.h"

#include "engine/Assets/ResourceManager.h"
#include "engine/Core/Log.h"
#include "engine/Input/InputManager.h"
#include "engine/Render/Renderer.h"

#include <glm/glm.hpp>
#include <SDL.h>

namespace sandbox {

SandboxApplication::SandboxApplication()
    : engine::Application("LearnEngine Sandbox", 1280, 720)
    , m_scene("SandboxMain") {}

bool SandboxApplication::OnInitialize() {
    auto& resources = GetContext().GetResources();

    // Load default shader pair through ResourceManager (cached)
    m_shader = resources.LoadShader("basic", "shaders/basic.vert", "shaders/basic.frag");
    if (!m_shader) {
        LE_LOG_ERROR("Failed to load basic shader.");
        return false;
    }

    SandboxScene::Populate(m_scene, resources);

    const float aspect = static_cast<float>(GetContext().GetWidth()) /
                         static_cast<float>(GetContext().GetHeight());
    m_camera.SetAspectRatio(aspect);
    m_camera.SetPosition(glm::vec3(0.0f, 3.0f, 8.0f));

    LE_LOG_INFO("Sandbox initialized. Click window to capture mouse. WASD + mouse to fly. ESC to quit.");
    return true;
}

void SandboxApplication::OnUpdate(float deltaTime) {
    auto& input = GetContext().GetInput();

    // Click to capture mouse for look; ESC handled globally in Application
    if (input.IsMouseCaptured() == false && input.IsKeyPressed(SDL_SCANCODE_RETURN)) {
        input.SetMouseCaptured(true);
    }

    if (!input.IsMouseCaptured() && input.IsKeyPressed(SDL_SCANCODE_SPACE)) {
        input.SetMouseCaptured(true);
    }

    UpdateCamera(deltaTime);
    m_scene.Update(deltaTime);
}

void SandboxApplication::UpdateCamera(float deltaTime) {
    auto& input = GetContext().GetInput();

    // === MODIFY HERE to change sandbox camera movement ===
    const bool forward  = input.IsKeyDown(SDL_SCANCODE_W);
    const bool backward = input.IsKeyDown(SDL_SCANCODE_S);
    const bool left     = input.IsKeyDown(SDL_SCANCODE_A);
    const bool right    = input.IsKeyDown(SDL_SCANCODE_D);
    const bool up       = input.IsKeyDown(SDL_SCANCODE_E);
    const bool down     = input.IsKeyDown(SDL_SCANCODE_Q);

    m_camera.ProcessKeyboard(deltaTime, forward, backward, left, right, up, down, 6.0f);

    if (input.IsMouseCaptured()) {
        m_camera.ProcessMouseMovement(input.GetMouseDeltaX(), input.GetMouseDeltaY(), 0.12f);
    }
}

void SandboxApplication::OnRender() {
    auto& renderer = GetContext().GetRenderer();
    renderer.RenderScene(m_scene, m_camera, *m_shader);
}

void SandboxApplication::OnShutdown() {
    LE_LOG_INFO("Sandbox shutdown.");
}

} // namespace sandbox
