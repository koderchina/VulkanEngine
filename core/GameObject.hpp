#pragma once

#include "TransformComponent.hpp"

#include <memory>
#include <unordered_map>

#include <glm/gtc/matrix_transform.hpp>

namespace Engine
{
    /// Marks a GameObject as a point light and stores its brightness; presence of this (non-null) is what PointLightRenderSystem checks for.
    struct PointLightComponent
    {
        float lightIntensity = 1.0f;
    };

    // Anything with a collection of properties and methods
    /**
     * @brief A scene entity: an optional Model to draw, a TransformComponent, and optionally a PointLightComponent.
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

        /**
         * @brief Creates a model-less GameObject with a PointLightComponent attached.
         * @param intensity Light intensity, stored in PointLightComponent::lightIntensity.
         * @param radius Point-light radius, stored in TransformComponent::scale.x.
         * @param color Light color.
         * @return The new point-light GameObject.
         */
        static GameObject makePointLight(float intensity = 10.0f, float radius = 0.1f, glm::vec3 color = glm::vec3(1.0f));

        glm::vec3 color{};
        TransformComponent transform{};
        std::unique_ptr<PointLightComponent> pointLight = nullptr;

        /// @return This object's unique id, used as the key in GameObject::Map.
        id_t getId() {return id;}
    private:
        GameObject(id_t id) : id{id} {}

        id_t id;
    };
}
