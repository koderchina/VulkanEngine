#include "Entity.hpp"

namespace Engine
{
    Entity::Entity(std::string entityName) : name(std::move(entityName))
    {
        transformPtr = addComponent<TransformComponent>();
    }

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
