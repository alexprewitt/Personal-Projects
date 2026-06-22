// =============================================================================
// File: SandboxScene.cpp
// System: Game / Sandbox
// =============================================================================
// Scene composition lives here — not in the engine. This demonstrates the
// intended separation: engine provides primitives, game places them in a world.
// =============================================================================

#include "sandbox/SandboxScene.h"

#include "engine/Core/Log.h"

#include <glm/glm.hpp>

namespace sandbox {

void SandboxScene::Populate(engine::Scene& scene, engine::ResourceManager& resources) {
    // Shared mesh handles from ResourceManager cache
    auto cubeMesh = resources.GetMesh("cube");
    auto planeMesh = resources.GetMesh("plane");
    auto gridMesh = resources.GetMesh("grid");
    auto checkerTex = resources.CreateCheckerboardTexture("checker", 256, 8);

    if (!cubeMesh || !planeMesh || !gridMesh) {
        LE_LOG_ERROR("SandboxScene failed to acquire base meshes.");
        return;
    }

    // === MODIFY HERE to change scene startup objects ===

    // Ground plane — large flat surface
    if (engine::Entity* ground = scene.CreateEntity("Ground")) {
        ground->SetMesh(planeMesh);
        ground->SetColor(glm::vec3(0.35f, 0.38f, 0.42f));
        ground->GetTransform().scale = glm::vec3(1.0f);
    }

    // Reference grid overlay (line primitive)
    if (engine::Entity* grid = scene.CreateEntity("Grid")) {
        grid->SetMesh(gridMesh);
        grid->SetColor(glm::vec3(0.55f, 0.58f, 0.65f));
        grid->GetTransform().position.y = 0.01f; // slight offset to reduce z-fighting
    }

    // Static colored cubes
    if (engine::Entity* redCube = scene.CreateEntity("RedCube")) {
        redCube->SetMesh(cubeMesh);
        redCube->SetColor(glm::vec3(0.85f, 0.25f, 0.25f));
        redCube->GetTransform().position = glm::vec3(-3.0f, 0.5f, -2.0f);
    }

    if (engine::Entity* greenCube = scene.CreateEntity("GreenCube")) {
        greenCube->SetMesh(cubeMesh);
        greenCube->SetColor(glm::vec3(0.25f, 0.75f, 0.35f));
        greenCube->GetTransform().position = glm::vec3(2.5f, 0.5f, 1.0f);
    }

    if (engine::Entity* blueCube = scene.CreateEntity("BlueCube")) {
        blueCube->SetMesh(cubeMesh);
        blueCube->SetColor(glm::vec3(0.25f, 0.45f, 0.9f));
        blueCube->GetTransform().position = glm::vec3(0.0f, 0.5f, 4.0f);
    }

    // Rotating centerpiece cube
    if (engine::Entity* spinner = scene.CreateEntity("SpinnerCube")) {
        spinner->SetMesh(cubeMesh);
        spinner->SetColor(glm::vec3(0.95f, 0.85f, 0.2f));
        spinner->GetTransform().position = glm::vec3(0.0f, 0.5f, 0.0f);
        spinner->SetSpinSpeed(45.0f);
    }

    // Textured cube — demonstrates uUseTexture path in basic.frag
    if (engine::Entity* textured = scene.CreateEntity("TexturedCube")) {
        textured->SetMesh(cubeMesh);
        textured->SetColor(glm::vec3(1.0f));
        textured->SetTexture(checkerTex);
        textured->GetTransform().position = glm::vec3(-1.5f, 0.5f, 2.0f);
        textured->GetTransform().scale = glm::vec3(1.2f);
    }

    LE_LOG_INFO("SandboxScene populated with demo entities.");
}

} // namespace sandbox
