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
        glm::vec3 color{1.0f};
        float intensity = 10.0f;
        float radius = 0.1f; // billboard radius (replaces transform.scale.x)
    };
}
