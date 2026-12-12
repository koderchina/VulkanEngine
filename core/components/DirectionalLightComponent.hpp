#pragma once

#include "Component.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

namespace Engine
{
    /**
     * @brief Marks an Entity as a directional light: parallel rays with no position and no falloff.
     *
     * The entity's TransformComponent is ignored; only `direction` defines where the light comes from.
     */
    class DirectionalLightComponent : public Component
    {
    public:
        /// World-space direction the light travels, from the light toward the scene (+Y points down in this engine). Need not be normalized.
        glm::vec3 direction{0.0f, 1.0f, 0.0f};
        /// Linear RGB colour of the emitted light.
        glm::vec3 color{1.0f};
        /// Brightness multiplier applied to `color`.
        float intensity = 1.0f;
    };
}
