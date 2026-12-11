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
    /**
     * @brief Loads and de-duplicates meshes and materials by path; owns the material descriptor pool and layout.
     *
     * Asking for the same path twice returns the same shared object, so entities that use the same
     * mesh or texture share one GPU copy. Materials hold descriptor sets allocated from the cache's
     * pool, so the cache must outlive every Material it handed out.
     */
    class AssetCache
    {
    public:
        /**
         * @brief Creates the descriptor pool and the material set layout (binding 0: albedo combined image sampler, fragment stage).
         * @param device Device the resources are created on.
         */
        explicit AssetCache(Device& device);
        ~AssetCache();

        AssetCache(const AssetCache&) = delete;
        AssetCache& operator=(const AssetCache&) = delete;

        /**
         * @brief Returns the mesh loaded from `path`, loading it on the first request.
         * @param path Path to a mesh file (.obj).
         */
        std::shared_ptr<Mesh> loadMesh(const std::string& path);
        /**
         * @brief Returns the material for an albedo texture, creating it on the first request.
         *
         * If the texture file cannot be loaded (or `albedoPath` is empty) the material uses a 1x1
         * white texture instead, and is cached under the same path.
         * @param albedoPath Path to the albedo texture file; "" gives the solid white material.
         */
        std::shared_ptr<Material> getMaterial(const std::string& albedoPath);
        /// @return One Material per material slot of `mesh`, in slot order, so it can be indexed by Mesh::Submesh::materialSlot.
        std::vector<std::shared_ptr<Material>> materialsFor(const Mesh& mesh);

        /// @return The layout of descriptor set 1 that every Material's descriptor set conforms to; include it in pipeline layouts that draw materials.
        DescriptorSetLayout& getMaterialSetLayout() { return *materialSetLayout; }

    private:
        Device& device;

        // Declaration order matters: materials hold sets from the pool, so the pool is declared first (destroyed last).
        std::unique_ptr<DescriptorPool> pool;
        std::unique_ptr<DescriptorSetLayout> materialSetLayout;
        std::unordered_map<std::string, std::shared_ptr<Mesh>> meshes;
        std::unordered_map<std::string, std::shared_ptr<Material>> materials;
    };
}
