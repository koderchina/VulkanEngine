#include "GameObject.hpp"

namespace Engine
{
    GameObject GameObject::makePointLight(float intensity, float radius, glm::vec3 color)
    {
        GameObject obj = GameObject::createGameObject();
        obj.color = color;
        obj.transform.scale.x = radius;
        obj.pointLight = std::make_unique<PointLightComponent>();
        obj.pointLight->lightIntensity = intensity;
        return obj;
    }
}