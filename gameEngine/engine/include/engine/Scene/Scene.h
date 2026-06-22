#pragma once

// =============================================================================
// File: Scene.h
// System: Scene
// =============================================================================
// Container for entities. Owns update/render orchestration at the scene level.
// Sandbox code builds scenes here — spawn objects, name them, set transforms.
//
// When to edit: Add scene graph hierarchy, serialization load/save, or layers.
// === MODIFY HERE to change scene startup objects (via SandboxScene) =========
// =============================================================================

#include "engine/Scene/Entity.h"

#include <memory>
#include <string>
#include <vector>

namespace engine {

class Scene {
public:
    Scene() = default;
    explicit Scene(std::string name);

    Entity* CreateEntity(const std::string& name);
    void Update(float deltaTime);

    const std::string& GetName() const { return m_name; }
    const std::vector<Entity*>& GetEntities() const { return m_entityPtrs; }

private:
    std::string m_name = "UntitledScene";
    std::vector<std::unique_ptr<Entity>> m_entities;
    std::vector<Entity*> m_entityPtrs; // stable pointers for renderer iteration
};

} // namespace engine
