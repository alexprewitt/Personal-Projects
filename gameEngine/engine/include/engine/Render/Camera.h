#pragma once

// =============================================================================
// File: Camera.h
// System: Render
// =============================================================================
// Fly camera with yaw/pitch orientation and perspective projection.
// View matrix = inverse of camera transform (look-at from position + front).
//
// When to edit: Add orbit camera, orthographic mode, or frustum culling helpers.
// === MODIFY HERE to change default camera behavior ===
// =============================================================================

#include <glm/glm.hpp>

namespace engine {

class Camera {
public:
    Camera();

    void SetPerspective(float fovDegrees, float aspect, float nearPlane, float farPlane);
    void SetPosition(const glm::vec3& position);
    void SetAspectRatio(float aspect);

    void ProcessMouseMovement(float deltaX, float deltaY, float sensitivity = 0.1f);
    void ProcessKeyboard(float deltaTime, bool forward, bool backward, bool left, bool right, bool up, bool down, float speed = 5.0f);

    glm::mat4 GetViewMatrix() const;
    glm::mat4 GetProjectionMatrix() const { return m_projection; }

    glm::vec3 GetPosition() const { return m_position; }
    glm::vec3 GetFront() const { return m_front; }

private:
    void UpdateVectors();

    glm::vec3 m_position{0.0f, 2.0f, 5.0f};
    glm::vec3 m_front{0.0f, 0.0f, -1.0f};
    glm::vec3 m_up{0.0f, 1.0f, 0.0f};
    glm::vec3 m_right{1.0f, 0.0f, 0.0f};
    glm::vec3 m_worldUp{0.0f, 1.0f, 0.0f};

    float m_yaw = -90.0f;
    float m_pitch = 0.0f;

    glm::mat4 m_projection{1.0f};
};

} // namespace engine
