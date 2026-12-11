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
        /// Axis of rotation through the origin; the default points up in the engine's Y-down convention.
        glm::vec3 axis{0.0f, -1.0f, 0.0f};
        /// Angular speed in radians per second.
        float speed = 1.0f;

        /// Rotates the owner's translation by `speed * deltaTime` radians around `axis`.
        void update(float deltaTime) override;
    };
}
