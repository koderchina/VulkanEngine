#pragma once

#include "Component.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

namespace Engine
{
    /// Rotates the owner's translation around `axis` through the origin every frame.
    class OrbitComponent : public Component
    {
    public:
        glm::vec3 axis{0.0f, -1.0f, 0.0f};
        float speed = 1.0f; // radians per second

        void update(float deltaTime) override;
    };
}
