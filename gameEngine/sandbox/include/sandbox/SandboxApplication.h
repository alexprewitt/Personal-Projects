#pragma once

// =============================================================================
// File: SandboxApplication.h
// System: Game / Sandbox (NOT engine core)
// =============================================================================
// Example game layer built on top of engine::Application.
// Shows how to wire scenes, camera, shaders, and input without modifying
// engine internals.
//
// When to edit: This is YOUR playground — duplicate this pattern for new games.
// =============================================================================

#include "engine/Core/Application.h"
#include "engine/Render/Camera.h"
#include "engine/Scene/Scene.h"

#include <memory>

namespace sandbox {

class SandboxScene;

class SandboxApplication : public engine::Application {
public:
    SandboxApplication();

protected:
    bool OnInitialize() override;
    void OnUpdate(float deltaTime) override;
    void OnRender() override;
    void OnShutdown() override;

private:
    void UpdateCamera(float deltaTime);

    std::unique_ptr<SandboxScene> m_sceneBuilder;
    engine::Scene m_scene;
    engine::Camera m_camera;
    std::shared_ptr<engine::Shader> m_shader;
    bool m_mouseCaptured = false;
};

} // namespace sandbox
