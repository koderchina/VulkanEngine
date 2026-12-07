#include "OrbitComponent.hpp"
#include "Entity.hpp"

#include <glm/gtc/matrix_transform.hpp>

#include <cassert>

namespace Engine
{
    void OrbitComponent::update(float deltaTime)
    {
        assert(owner && "OrbitComponent has no owner");

        auto rotation = glm::rotate(glm::mat4(1.0f), speed * deltaTime, axis);
        auto& t = owner->transform().translation;
        t = glm::vec3(rotation * glm::vec4(t, 1.0f));
    }
}
