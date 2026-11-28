#include "Material.hpp"

#include <utility>

namespace Engine
{
    Material::Material(std::shared_ptr<Image> albedo, VkDescriptorSet descriptorSet)
        : albedo{std::move(albedo)}, descriptorSet{descriptorSet}
    {
    }
}
