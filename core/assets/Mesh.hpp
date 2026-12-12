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
    /**
     * @brief Device-local vertex and index buffers for one mesh, plus the submesh ranges that split it by material.
     *
     * Geometry only: which texture each submesh uses is described by material slots
     * (see getMaterialTexPaths()), resolved to Material objects elsewhere.
     */
    class Mesh
    {
    public:
        /// Per-vertex data as laid out in the vertex buffer (binding 0, locations 0-3).
        struct Vertex
        {
            /// Model-space position (location 0).
            glm::vec3 position{};
            /// Per-vertex colour (location 1).
            glm::vec3 color{};
            /// Model-space normal (location 2).
            glm::vec3 normal{};
            /// Texture coordinates (location 3).
            glm::vec2 uv{};

            /// @return The single vertex-buffer binding description (stride = sizeof(Vertex), per-vertex rate).
            static std::vector<VkVertexInputBindingDescription> getBindingDescriptions();
            /// @return One attribute description per member, matching the shader input locations.
            static std::vector<VkVertexInputAttributeDescription> getAttributeDescriptions();

            /// Member-wise comparison, used to de-duplicate vertices while loading.
            bool operator==(const Vertex &other) const
            {
                return position == other.position
                    && color == other.color
                    && normal == other.normal
                    && uv == other.uv;
            }
        };

        /// A contiguous range of the index buffer that is drawn with one material.
        struct Submesh
        {
            /// Offset of the first index of the range in the index buffer.
            uint32_t firstIndex = 0;
            /// Number of indices in the range.
            uint32_t indexCount = 0;
            /// Index into the mesh's material slots (see getMaterialTexPaths()).
            uint32_t materialSlot = 0;
        };

        /// CPU-side mesh data that is collected first and then uploaded by the Mesh constructor.
        struct Builder
        {
            /// De-duplicated vertices.
            std::vector<Vertex> vertices{};
            /// Triangle-list indices into `vertices`, grouped by submesh.
            std::vector<uint32_t> indices{};
            /// Index ranges, one per material used.
            std::vector<Submesh> submeshes{};
            /// Albedo texture path per material slot ("" when the material has no texture).
            std::vector<std::string> materialTexturePaths{};

            /**
             * @brief Fills the builder from a Wavefront .obj file (tinyobjloader).
             *
             * Identical vertices are merged, and triangles are bucketed by material so each
             * material becomes one Submesh. Texture paths from the .mtl are resolved relative to
             * the .obj's directory. Throws std::runtime_error if the file cannot be parsed.
             * @param path Path to the .obj file.
             */
            void loadModel(const std::string& path);
        };

        /**
         * @brief Uploads the builder's data into device-local vertex and index buffers (via staging buffers).
         * @param device Device the buffers are created on.
         * @param builder Source data; it must contain at least 3 vertices.
         */
        Mesh(Device& device, const Builder& builder);
        ~Mesh();

        Mesh(const Mesh&) = delete;
        Mesh& operator=(const Mesh&) = delete;

        /**
         * @brief Convenience factory: Builder::loadModel() followed by the constructor.
         * @param device Device the buffers are created on.
         * @param path Path to the .obj file.
         */
        static std::unique_ptr<Mesh> createMeshFromFile(Device& device, const std::string& path);

        /// @return The submesh ranges, one per material slot used.
        const std::vector<Submesh>& getSubmeshes() const { return submeshes; }
        /// @return Albedo texture path per material slot; pass the mesh to AssetCache::materialsFor() to resolve them.
        const std::vector<std::string>& getMaterialTexPaths() const { return materialTexturePaths; }

        /// Binds the vertex buffer (and the index buffer if the mesh has one); call before draw() or drawSubmesh().
        void bind(VkCommandBuffer commandBuffer);
        /// Draws the whole mesh: vkCmdDrawIndexed() over every index, or vkCmdDraw() if there is no index buffer.
        void draw(VkCommandBuffer commandBuffer);
        /// Draws one index range with vkCmdDrawIndexed(). Does nothing if the mesh has no index buffer.
        void drawSubmesh(VkCommandBuffer commandBuffer, const Submesh& submesh);

        /// @return Smallest x/y/z over all vertex positions: one corner of the model-space AABB. Apply the entity's transform to get world bounds.
        const glm::vec3& getBoundsMin() const {return boundsMin;}
        /// @return Largest x/y/z over all vertex positions: the opposite corner of the model-space AABB.
        const glm::vec3& getBoundsMax() const {return boundsMax;}

    private:
        /// Copies `vertices` into a device-local vertex buffer through a staging buffer.
        void createVertexBuffers(const std::vector<Vertex>& vertices);
        /// Copies `indices` into a device-local index buffer through a staging buffer; skipped when `indices` is empty.
        void createIndexBuffers(const std::vector<uint32_t>& indices);

        Device& device;

        std::unique_ptr<Buffer> vertexBuffer;
        uint32_t vertexCount = 0;
        /// Model-space axis-aligned bounding box, computed once from the vertices. The Mesh is a shared asset, so it holds no world-space bounds.
        glm::vec3 boundsMin{0.0f};
        glm::vec3 boundsMax{0.0f};

        std::unique_ptr<Buffer> indexBuffer;
        uint32_t indexCount = 0;
        bool hasIndexBuffer = false;
        std::vector<std::string> materialTexturePaths{};
        std::vector<Submesh> submeshes;
    };
}
