#pragma once

// =============================================================================
// File: SandboxScene.h
// System: Game / Sandbox
// =============================================================================
// Builds the demo scene: ground plane, grid, colored cubes, one textured cube.
// === MODIFY HERE to change scene startup objects ===
// =============================================================================

#include "engine/Assets/ResourceManager.h"
#include "engine/Scene/Scene.h"

namespace sandbox {

class SandboxScene {
public:
    static void Populate(engine::Scene& scene, engine::ResourceManager& resources);
};

} // namespace sandbox
