#pragma once

#include "Component.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace Engine
{
    /// Position/rotation/scale of an Entity and the matrices built from them.
    class TransformComponent : public Component
    {
    public:
        /// Position offset in world units.
        glm::vec3 translation{};
        /// Per-axis scale factors.
        glm::vec3 scale{1.0f, 1.0f, 1.0f};
        /// Tait-Bryan angles in radians, applied in the order Y, X, Z.
        glm::vec3 rotation{};

        // Matrix corrsponds to Translate * Ry * Rx * Rz * Scale
        // Rotations correspond to Tait-bryan angles of Y(1), X(2), Z(3)
        // https://en.wikipedia.org/wiki/Euler_angles#Rotation_matrix
        /// @return The model matrix Translate * Ry * Rx * Rz * Scale built from translation/rotation/scale.
        glm::mat4 mat4() const;
        /// @return Inverse-transpose of the rotation/scale part, for transforming normals.
        glm::mat3 normalMatrix() const;
    };
}
