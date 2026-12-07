#pragma once

#include "TransformComponent.hpp"

#include <memory>
#include <unordered_map>

#include <glm/gtc/matrix_transform.hpp>

namespace Engine
{
    // Anything with a collection of properties and methods
    /**
     * @brief A scene entity: a TransformComponent and a color.
     *
     * Holds no Vulkan handles directly - rendering is driven by the render
     * systems (SolidRenderSystem, PointLightRenderSystem) reading a GameObject::Map
     * and dispatching based on which components are present.
     */
    class GameObject
    {
    public:
        using id_t = unsigned int;
        using Map = std::unordered_map<id_t, GameObject>;

        /// @return A new GameObject with a fresh, process-unique id_t.
        static GameObject createGameObject()
        {
            static id_t currId = 0;
            return GameObject{currId++};
        }

        GameObject(const GameObject&) = delete;
        GameObject &operator=(const GameObject&) = delete;
        GameObject(GameObject &&) = default;
        GameObject &operator=(GameObject&&) = default;

        glm::vec3 color{};
        TransformComponent transform{};

        /// @return This object's unique id, used as the key in GameObject::Map.
        id_t getId() {return id;}
    private:
        GameObject(id_t id) : id{id} {}

        id_t id;
    };
}
