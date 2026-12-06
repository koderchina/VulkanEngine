#pragma once

#include "Device.hpp"
#include "Buffer.hpp"

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

namespace Engine
{
    /// Vertex/index buffers for one mesh plus the submesh ranges. Geometry only (was Model).
    class Mesh
    {
    public:
        struct Vertex
        {
            glm::vec3 position{};
            glm::vec3 color{};
            glm::vec3 normal{};
            glm::vec2 uv{};

            static std::vector<VkVertexInputBindingDescription> getBindingDescriptions();
            static std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions();

            bool operator==(const Vertex &other) const
            {
                return position == other.position
                    && color == other.color
                    && normal == other.normal
                    && uv == other.uv;
            }
        };

        /// Index range drawn with one material.
        struct Submesh
        {
            uint32_t firstIndex = 0;
            uint32_t indexCount = 0;
            uint32_t materialSlot = 0;
        };

        struct Builder
        {
            std::vector<Vertex> vertices{};
            std::vector<uint32_t> indices{};
            std::vector<Submesh> submeshes{};
            std::vector<std::string> materialTexturePaths{};

            void loadModel(const std::string& path);
        };

        Mesh(Device& device, const Builder& builder);
        ~Mesh();

        Mesh(const Mesh&) = delete;
        Mesh& operator=(const Mesh&) = delete;

        static std::unique_ptr<Mesh> createMeshFromFile(Device& device, const std::string& path);

        const std::vector<Submesh>& getSubmeshes() const { return submeshes; }
        const std::vector<std::string>& getMaterialTexPaths() const { return materialTexturePaths; }

        void bind(VkCommandBuffer commandBuffer);
        void draw(VkCommandBuffer commandBuffer);
        void drawSubmesh(VkCommandBuffer commandBuffer, const Submesh& submesh);

    private:
        void createVertexBuffers(const std::vector<Vertex>& vertices);
        void createIndexBuffers(const std::vector<uint32_t>& indices);

        Device& device;

        std::unique_ptr<Buffer> vertexBuffer;
        uint32_t vertexCount = 0;

        std::unique_ptr<Buffer> indexBuffer;
        uint32_t indexCount = 0;
        bool hasIndexBuffer = false;
        std::vector<std::string> materialTexturePaths{};
        std::vector<Submesh> submeshes;
    };
}
