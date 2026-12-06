#include "AssetCache.hpp"

#include <iostream>
#include <stdexcept>

constexpr uint32_t MAX_POOL_SIZE = 1024;

namespace Engine
{
    AssetCache::AssetCache(Device& device) : device{device}
    {
        // Create descriptor pool for textures
        pool = DescriptorPool::Builder(device)
            .setMaxSets(MAX_POOL_SIZE)
            .addPoolSize(VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, MAX_POOL_SIZE)
            .build();

        // Create descriptor set layout for textures
        materialSetLayout = DescriptorSetLayout::Builder(device)
            .addBinding(0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, VK_SHADER_STAGE_FRAGMENT_BIT)
            .build();
    }

    AssetCache::~AssetCache() = default;

    std::shared_ptr<Mesh> AssetCache::loadMesh(const std::string& path)
    {
        auto it = meshes.find(path);
        if (it != meshes.end())
        {
            return it->second;
        }

        auto mesh = Mesh::createMeshFromFile(device, path);
        meshes[path] = std::move(mesh);
        return meshes[path];
    }

    std::shared_ptr<Material> AssetCache::getMaterial(const std::string& albedoPath)
    {
        auto it = materials.find(albedoPath);
        if (it != materials.end())
        {
            return it->second;
        }

        auto albedo = Image::createImageFromFile(device, albedoPath);
        if(!albedo)
        {
            albedo = Image::createSolidColor(device);
            std::cout << "Material texture (solid white fallback): \"" << albedoPath << "\"\n";
        }
        else
        {
            std::cout << "Material texture: " << albedoPath << "\n";
        }

        VkDescriptorImageInfo imageInfo{};
        imageInfo.imageLayout = albedo->getLayout();
        imageInfo.imageView = albedo->getView();
        imageInfo.sampler = albedo->getSampler();

        VkDescriptorSet set = VK_NULL_HANDLE;
        if (!DescriptorWriter(*materialSetLayout, *pool).writeImage(0, &imageInfo).build(set))
        {
            throw std::runtime_error("AssetCache: material descriptor pool exhausted");
        }

        auto material = std::make_shared<Material>(std::move(albedo), set);
        materials[albedoPath] = std::move(material);

        return materials[albedoPath];
    }

    std::vector<std::shared_ptr<Material>> AssetCache::materialsFor(const Mesh& mesh)
    {
        std::vector<std::shared_ptr<Material>> meshMaterials{};
        auto paths = mesh.getMaterialTexPaths();
        for (auto& p : paths)
        {
            meshMaterials.push_back(getMaterial(p));
        }

        return meshMaterials;
    }
}
