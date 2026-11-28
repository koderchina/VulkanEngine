#pragma once

#include "Image.hpp"

#include <memory>

#include <vulkan/vulkan.h>

namespace Engine
{
    /// One albedo texture plus the descriptor set (set = 1) that binds it.
    class Material
    {
    public:
        Material(std::shared_ptr<Image> albedo, VkDescriptorSet descriptorSet);

        VkDescriptorSet getDescriptorSet() const { return descriptorSet; }
        const std::shared_ptr<Image>& getAlbedo() const { return albedo; }

    private:
        std::shared_ptr<Image> albedo;   // keeps the VkImage alive as long as the material
        VkDescriptorSet descriptorSet;   // allocated from AssetCache's pool, freed with the pool
    };
}
