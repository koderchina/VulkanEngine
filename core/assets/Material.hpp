#pragma once

#include "Image.hpp"

#include <memory>

#include <vulkan/vulkan.h>

namespace Engine
{
    /// One albedo texture plus the descriptor set (set = 1) that binds it. Created by AssetCache.
    class Material
    {
    public:
        /**
         * @param albedo Albedo texture; the material keeps it alive.
         * @param descriptorSet Descriptor set that already binds `albedo`; allocated from the AssetCache's pool.
         */
        Material(std::shared_ptr<Image> albedo, VkDescriptorSet descriptorSet);

        /// @return The descriptor set to bind at set 1 before drawing with this material.
        VkDescriptorSet getDescriptorSet() const { return descriptorSet; }
        /// @return The albedo texture.
        const std::shared_ptr<Image>& getAlbedo() const { return albedo; }

    private:
        std::shared_ptr<Image> albedo;   // keeps the VkImage alive as long as the material
        VkDescriptorSet descriptorSet;   // allocated from AssetCache's pool, freed with the pool
    };
}
