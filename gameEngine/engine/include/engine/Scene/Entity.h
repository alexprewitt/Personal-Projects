#pragma once

// =============================================================================
// File: Entity.h
// System: Scene
// =============================================================================
// A scene object: transform + optional mesh + optional texture + tint color.
// This is intentionally simple OOP — not a full ECS — so the data flow is
// easy to trace when learning.
//
// When to edit: Add components (scripts, colliders, lights) as new fields or
// a small variant-based component bag.
// === EXTENSION POINT: add new per-object properties here ====================
// =============================================================================

#include "engine/Scene/Transform.h"

#include <glm/glm.hpp>
#include <memory>
#include <string>

namespace engine {

class Mesh;
class Texture;

class Entity {
public:
    explicit Entity(std::string name);

    void Update(float deltaTime);

    const std::string& GetName() const { return m_name; }
    Transform& GetTransform() { return m_transform; }
    const Transform& GetTransform() const { return m_transform; }

    void SetMesh(std::shared_ptr<Mesh> mesh) { m_mesh = std::move(mesh); }
    Mesh* GetMesh() const { return m_mesh.get(); }
    bool HasMesh() const { return m_mesh != nullptr; }

    void SetTexture(std::shared_ptr<Texture> texture) { m_texture = std::move(texture); }
    Texture* GetTexture() const { return m_texture.get(); }
    bool HasTexture() const { return m_texture != nullptr; }

    void SetColor(const glm::vec3& color) { m_color = color; }
    glm::vec3 GetColor() const { return m_color; }

    void SetActive(bool active) { m_active = active; }
    bool IsActive() const { return m_active; }

    // Rotation speed in degrees/sec around Y axis (demo helper)
    void SetSpinSpeed(float degreesPerSecond) { m_spinSpeed = degreesPerSecond; }
    float GetSpinSpeed() const { return m_spinSpeed; }

private:
    std::string m_name;
    Transform m_transform;
    std::shared_ptr<Mesh> m_mesh;
    std::shared_ptr<Texture> m_texture;
    glm::vec3 m_color{1.0f};
    bool m_active = true;
    float m_spinSpeed = 0.0f;
};

} // namespace engine
