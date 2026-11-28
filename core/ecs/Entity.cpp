#include "Entity.hpp"

namespace Engine
{
    void Entity::update(float deltaTime)
    {
        if (!active)
        {
            return;
        }

        for (auto& component : components)
        {
            component->update(deltaTime);
        }
    }
}
