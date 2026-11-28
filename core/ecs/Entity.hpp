#pragma once

#include "Component.hpp"

#include <string>
#include <vector>
#include <memory>
#include <type_traits>
#include <utility>

namespace Engine
{
    /// A named bag of Components. Components keep an Entity* back-pointer, so an Entity must never move.
    class Entity
    {
    public:
        explicit Entity(std::string entityName) : name(std::move(entityName)) {}

        Entity(const Entity&) = delete;
        Entity& operator=(const Entity&) = delete;
        Entity(Entity&&) = delete;
        Entity& operator=(Entity&&) = delete;

        const std::string& getName() const { return name; }
        bool isActive() const { return active; }
        void setActive(bool isActive) { active = isActive; }

        void update(float deltaTime);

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

        // TODO (Step 9): dynamic_cast per call is fine for a few components; replace with a type_index map if it gets slow.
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

        template<typename T> bool removeComponent()
        {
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

    private:
        std::string name;
        bool active = true;
        std::vector<std::unique_ptr<Component>> components;
    };
}
