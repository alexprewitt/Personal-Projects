#pragma once

// =============================================================================
// File: Transform.h
// System: Scene
// =============================================================================
// Local transform: position, euler rotation (degrees), and scale.
// Model matrix = T * R * S (standard TRS order).
//
// When to edit: Add quaternion rotation or parent/child hierarchy.
// =============================================================================

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

namespace engine {

struct Transform {
    glm::vec3 position{0.0f};
    glm::vec3 rotation{0.0f}; // Euler degrees: pitch(X), yaw(Y), roll(Z)
    glm::vec3 scale{1.0f};

    glm::mat4 GetModelMatrix() const {
        glm::mat4 model(1.0f);
        model = glm::translate(model, position);
        model = glm::rotate(model, glm::radians(rotation.y), glm::vec3(0, 1, 0));
        model = glm::rotate(model, glm::radians(rotation.x), glm::vec3(1, 0, 0));
        model = glm::rotate(model, glm::radians(rotation.z), glm::vec3(0, 0, 1));
        model = glm::scale(model, scale);
        return model;
    }
};

} // namespace engine
