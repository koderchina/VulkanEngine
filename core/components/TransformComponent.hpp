#pragma once

#include "Component.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace Engine
{
    /// Position/rotation/scale of an Entity and the matrices built from them (moved from GameObject.hpp).
    class TransformComponent : public Component
    {
    public:
        glm::vec3 translation{};
        glm::vec3 scale{1.0f, 1.0f, 1.0f};
        glm::vec3 rotation{}; // Tait-Bryan angles, applied Y(1), X(2), Z(3)

        /// @return Translate * Ry * Rx * Rz * Scale.
        glm::mat4 mat4() const;
        /// @return Inverse-transpose of the rotation/scale part, for transforming normals.
        glm::mat3 normalMatrix() const;
    };
}
