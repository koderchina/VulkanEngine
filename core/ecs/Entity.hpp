#pragma once

#include "Component.hpp"
#include "TransformComponent.hpp"

#include <string>
#include <vector>
#include <memory>
#include <type_traits>
#include <utility>

namespace Engine
{
    // class TransformComponent;
    /**
     * @brief A named bag of Components; the unit that scenes, systems and queries work with.
     *
     * Every entity owns a TransformComponent from construction. Components keep an Entity*
     * back-pointer, so an Entity must never move (copy and move are deleted).
     * An inactive entity is skipped by update() and by Scene::forEach().
     */
    class Entity
    {
    public:
        /**
         * @brief Creates the entity and its TransformComponent.
         * @param entityName Human-readable name.
         */
        explicit Entity(std::string entityName);

        Entity(const Entity&) = delete;
        Entity& operator=(const Entity&) = delete;
        Entity(Entity&&) = delete;
        Entity& operator=(Entity&&) = delete;

        /// @return The entity's name.
        const std::string& getName() const { return name; }
        /// @return false if the entity is switched off (skipped by update() and Scene::forEach()).
        bool isActive() const { return active; }
        /// Switches the entity on or off.
        void setActive(bool isActive) { active = isActive; }

        /**
         * @brief Calls Component::update() on every component; does nothing while the entity is inactive.
         * @param deltaTime Frame time in seconds.
         */
        void update(float deltaTime);

        /**
         * @brief Constructs a component of type T, attaches it and returns a pointer to it.
         *
         * The component is owned by the entity. Its owner is set before Component::initialize()
         * runs, so initialize() may read the owner.
         * @tparam T Component type; must derive from Component.
         * @tparam Args Constructor argument types of T.
         * @param args Arguments forwarded to T's constructor.
         * @return Non-owning pointer to the new component, valid until it is removed or the entity dies.
         */
        template<typename T, typename... Args> T* addComponent(Args&&... args)
        {
            static_assert(std::is_base_of<Component, T>::value, "T must derive from Component");

            auto component = std::make_unique<T>(std::forward<Args>(args)...);
            T* componentPtr = component.get();
            componentPtr->setOwner(this);
            components.push_back(std::move(component));
            componentPtr->initialize(); // after setOwner so the component can read its owner
            return componentPtr;
        }

        /**
         * @brief Finds the first attached component that is a T.
         *
         * Uses dynamic_cast per component, which is fine for a handful of components per entity.
         * @tparam T Component type to look for (derived types match too).
         * @return Pointer to the component, or nullptr if the entity has none.
         */
        template<typename T> T* getComponent()
        {
            for (auto& component : components)
            {
                if (T* result = dynamic_cast<T*>(component.get()))
                {
                    return result;
                }
            }
            return nullptr;
        }

        /**
         * @brief Destroys the first attached component that is a T.
         *
         * TransformComponent cannot be removed (enforced at compile time), because transform() relies on it.
         * @tparam T Component type to remove.
         * @return true if a component was removed, false if the entity had none.
         */
        template<typename T> bool removeComponent()
        {
            static_assert(!std::is_same_v<T, TransformComponent>, "Cannot remove TransformComponent");
            for (auto it = components.begin(); it != components.end(); ++it)
            {
                if (dynamic_cast<T*>(it->get()))
                {
                    components.erase(it);
                    return true;
                }
            }
            return false;
        }

        /// @return The entity's TransformComponent (always present).
        TransformComponent& transform()
        {
            return *transformPtr;
        }

    private:
        std::string name;
        bool active = true;
        std::vector<std::unique_ptr<Component>> components;
        TransformComponent* transformPtr = nullptr;
    };
}
