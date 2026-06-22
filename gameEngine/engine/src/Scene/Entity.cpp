// =============================================================================
// File: Entity.cpp
// System: Scene
// =============================================================================

#include "engine/Scene/Entity.h"

namespace engine {

Entity::Entity(std::string name)
    : m_name(std::move(name)) {}

void Entity::Update(float deltaTime) {
    if (m_spinSpeed != 0.0f) {
        m_transform.rotation.y += m_spinSpeed * deltaTime;
    }
}

} // namespace engine
