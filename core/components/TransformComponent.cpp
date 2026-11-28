#include "TransformComponent.hpp"

namespace Engine
{
    // TODO (Step 2): move mat4() and normalMatrix() here verbatim from GameObject.cpp.
    glm::mat4 TransformComponent::mat4() const
    {
        return glm::mat4{1.0f};
    }

    glm::mat3 TransformComponent::normalMatrix() const
    {
        return glm::mat3{1.0f};
    }
}
