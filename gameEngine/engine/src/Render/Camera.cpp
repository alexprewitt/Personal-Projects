// =============================================================================
// File: Camera.cpp
// System: Render
// =============================================================================
// Yaw/pitch fly camera — standard FPS-style movement along camera axes.
// View matrix uses glm::lookAt(position, position + front, up).
// =============================================================================

#include "engine/Render/Camera.h"

#include <algorithm>

#include <glm/gtc/matrix_transform.hpp>

namespace engine {

Camera::Camera() {
    UpdateVectors();
    SetPerspective(45.0f, 16.0f / 9.0f, 0.1f, 200.0f);
}

void Camera::SetPerspective(float fovDegrees, float aspect, float nearPlane, float farPlane) {
    m_projection = glm::perspective(glm::radians(fovDegrees), aspect, nearPlane, farPlane);
}

void Camera::SetPosition(const glm::vec3& position) {
    m_position = position;
}

void Camera::SetAspectRatio(float aspect) {
    SetPerspective(45.0f, aspect, 0.1f, 200.0f);
}

void Camera::ProcessMouseMovement(float deltaX, float deltaY, float sensitivity) {
    m_yaw += deltaX * sensitivity;
    m_pitch -= deltaY * sensitivity;

    // Prevent gimbal flip
    m_pitch = std::clamp(m_pitch, -89.0f, 89.0f);

    UpdateVectors();
}

void Camera::ProcessKeyboard(float deltaTime, bool forward, bool backward, bool left, bool right, bool up, bool down, float speed) {
    const float velocity = speed * deltaTime;

    if (forward)  m_position += m_front * velocity;
    if (backward) m_position -= m_front * velocity;
    if (left)     m_position -= m_right * velocity;
    if (right)    m_position += m_right * velocity;
    if (up)       m_position += m_worldUp * velocity;
    if (down)     m_position -= m_worldUp * velocity;
}

glm::mat4 Camera::GetViewMatrix() const {
    return glm::lookAt(m_position, m_position + m_front, m_up);
}

void Camera::UpdateVectors() {
    glm::vec3 front;
    front.x = cos(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    front.y = sin(glm::radians(m_pitch));
    front.z = sin(glm::radians(m_yaw)) * cos(glm::radians(m_pitch));
    m_front = glm::normalize(front);

    m_right = glm::normalize(glm::cross(m_front, m_worldUp));
    m_up = glm::normalize(glm::cross(m_right, m_front));
}

} // namespace engine
