#include "Scene.hpp"

namespace Engine
{
    Entity& Scene::createEntity(const std::string& name)
    {
        entities.push_back(std::make_unique<Entity>(name));
        return *entities.back();
    }

    void Scene::update(float dt)
    {
        for (auto& entity : entities)
        {
            entity->update(dt);
        }
    }
} // namespace Engine
