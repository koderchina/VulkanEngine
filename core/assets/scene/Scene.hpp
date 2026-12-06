#pragma once

#include "Entity.hpp"

#include <vector>
#include <memory>

namespace Engine
{
    class Scene
    {
    public:
        Entity& createEntity(const std::string& name);
        // Updates entities by calling their update function
        void update(float dt);
        Entity* getActiveCamera() const {return activeCamera;}
        void setActiveCamera(Entity* e) {activeCamera = e;}

        // For each entity that hass ALL of Ts, call fn(entity, T&...)
        template<typename... Ts, typename Fn>
            void forEach(Fn&& fn);
    private:
        std::vector<std::unique_ptr<Entity>> entities;
        Entity* activeCamera = nullptr;
    };

    // Ts... is the list of component types
    template<typename... Ts, typename Fn>
        void Scene::forEach(Fn&& fn)
    {
        for (auto& entity : entities)
        {
            if (!entity->isActive())
            {
                continue;
            }
            // Calls getComponent once for each type in the pack and joins the results with &&
            // The condition is true only if the entity has every requested component
            if ((entity->getComponent<Ts>() && ...))
            {
                fn(*entity, *entity->getComponent<Ts>()...);
            }
        }
    }
} // namespace Engine

