#pragma once

#include "Entity.hpp"

#include <vector>
#include <memory>

namespace Engine
{
    /**
     * @brief Owns every Entity and offers queries over them.
     *
     * Entities are heap-allocated, so references returned by createEntity() stay valid for the
     * lifetime of the scene. Systems read the scene through forEach(); components change themselves
     * through update().
     */
    class Scene
    {
    public:
        /**
         * @brief Creates an entity (it starts with a TransformComponent) and returns it.
         * @param name Human-readable name of the entity.
         * @return Reference to the new entity, valid as long as the scene lives.
         */
        Entity& createEntity(const std::string& name);
        /**
         * @brief Calls Entity::update() on every entity (inactive ones skip their components).
         * @param dt Frame time in seconds.
         */
        void update(float dt);
        /// @return The entity that provides the view (expected to have a CameraComponent), or nullptr if none was set.
        Entity* getActiveCamera() const {return activeCamera;}
        /// Sets the entity that provides the view; the scene does not take ownership beyond what createEntity() already gave it.
        void setActiveCamera(Entity* e) {activeCamera = e;}

        /**
         * @brief Calls `fn` for every active entity that has all of the component types `Ts`.
         *
         * Example: `scene.forEach<MeshComponent>([](Entity& e, MeshComponent& mc) { ... });`
         * @tparam Ts Component types the entity must all have.
         * @tparam Fn Callable taking `(Entity&, Ts&...)`.
         * @param fn Callback invoked once per matching entity.
         */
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

