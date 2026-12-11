#pragma once

#include "Component.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

namespace Engine
{
    /// Marks an Entity as a point light. Position comes from the entity's TransformComponent.
    class PointLightComponent : public Component
    {
    public:
        /// Linear RGB colour of the emitted light.
        glm::vec3 color{1.0f};
        /// Brightness multiplier applied to `color`.
        float intensity = 10.0f;
        /// Radius of the billboard drawn at the light's position, in world units.
        float radius = 0.1f;
    };
}
