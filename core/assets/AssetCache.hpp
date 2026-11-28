#pragma once

#include "Device.hpp"
#include "Descriptors.hpp"
#include "Image.hpp"
#include "Mesh.hpp"
#include "Material.hpp"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace Engine
{
    /// Loads and de-duplicates meshes, textures and materials by path; owns the material descriptor pool/layout.
    class AssetCache
    {
    public:
        explicit AssetCache(Device& device);
        ~AssetCache();

        AssetCache(const AssetCache&) = delete;
        AssetCache& operator=(const AssetCache&) = delete;

        std::shared_ptr<Mesh> loadMesh(const std::string& path);
        /// @param albedoPath "" returns the solid white material.
        std::shared_ptr<Material> getMaterial(const std::string& albedoPath);
        /// @return One Material per slot of `mesh`, in slot order.
        std::vector<std::shared_ptr<Material>> materialsFor(const Mesh& mesh);

        const DescriptorSetLayout& getMaterialSetLayout() const { return *materialSetLayout; }

    private:
        Device& device;

        // Declaration order matters: materials hold sets from the pool, so the pool is declared first (destroyed last).
        std::unique_ptr<DescriptorPool> pool;
        std::unique_ptr<DescriptorSetLayout> materialSetLayout;
        std::unordered_map<std::string, std::shared_ptr<Mesh>> meshes;
        std::unordered_map<std::string, std::shared_ptr<Material>> materials;
    };
}
