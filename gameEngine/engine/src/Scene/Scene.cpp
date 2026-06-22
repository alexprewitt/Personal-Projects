// =============================================================================
// File: Scene.cpp
// System: Scene
// =============================================================================

#include "engine/Scene/Scene.h"

namespace engine {

Scene::Scene(std::string name)
    : m_name(std::move(name)) {}

Entity* Scene::CreateEntity(const std::string& name) {
    auto entity = std::make_unique<Entity>(name);
    Entity* ptr = entity.get();
    m_entities.push_back(std::move(entity));
    m_entityPtrs.push_back(ptr);
    return ptr;
}

void Scene::Update(float deltaTime) {
    for (Entity* entity : m_entityPtrs) {
        if (entity->IsActive()) {
            entity->Update(deltaTime);
        }
    }
}

} // namespace engine
