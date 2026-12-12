#pragma once
#include "Device.hpp"
#include "Pipeline.hpp"
#include "Descriptors.hpp"
#include "FrameInfo.hpp"

#include <memory>
#include <string>

namespace Engine
{
    /**
     * @brief Fullscreen-triangle pipeline that shades pixels from the G-buffer textures.
     *
     * Descriptor set 0 is the global uniform buffer; set 1 holds combined image samplers:
     * binding 0 albedo, binding 1 normal, binding 2 position (G-buffer), binding 3 the sun's
     * shadow map. The pipeline has no vertex input and no depth attachment (the vertex shader
     * generates the triangle from gl_VertexIndex).
     * Owns the set layout, a private descriptor pool, the G-buffer sampler (nearest filtering,
     * clamp to edge), the shadow comparison sampler, the pipeline layout and the pipeline.
     */
    class LightingSystem
    {
    public:
        /**
         * @param device Device the resources are created on.
         * @param colorFormat Format of the colour attachment the pipeline renders into; it must equal the format of the target the owning pass attaches.
         * @param globalSetLayout Layout of set 0 (the global uniform buffer).
         * @param vertexShaderPath Path to the compiled fullscreen vertex shader (.spv).
         * @param fragmentShaderPath Path to the compiled lighting fragment shader (.spv).
         */
        LightingSystem(
            Device& device,
            VkFormat colorFormat,
            const DescriptorSetLayout& globalSetLayout,
            const std::string& vertexShaderPath,
            const std::string& fragmentShaderPath
        );
        /// Destroys the sampler and the pipeline layout (the other members clean up themselves).
        ~LightingSystem();

        LightingSystem(const LightingSystem &) = delete;
        LightingSystem &operator=(const LightingSystem &) = delete;

        /**
         * @brief Points set 1 at the given G-buffer and shadow-map views; allocates the set on the first call and overwrites it afterwards.
         *
         * Call it again whenever the images are recreated (e.g. after a resize). The views are
         * expected to be in SHADER_READ_ONLY_OPTIMAL when render() executes.
         * @param albedoView View of the albedo target (binding 0).
         * @param normalView View of the world-space normal target (binding 1).
         * @param positionView View of the world-space position target (binding 2).
         * @param shadowView Depth view of the sun's shadow map (binding 3), read through the comparison sampler.
         */
        void updateGBuffer(
            VkImageView albedoView,
            VkImageView normalView,
            VkImageView positionView,
            VkImageView shadowView
        );

        /**
         * @brief Binds the pipeline and descriptor sets 0 and 1, then draws the fullscreen triangle (vkCmdDraw with 3 vertices).
         * @note updateGBuffer() must have been called first.
         * @param frameInfo Provides the command buffer and the global descriptor set.
         */
        void render(FrameInfo& frameInfo);
    private:
        /// Calls vkCreatePipelineLayout() with the global set and the G-buffer set (no push constants).
        void createPipelineLayout(const DescriptorSetLayout& globalSetLayout);
        /// Builds the fullscreen pipeline: no vertex input, depth test and write disabled.
        void createPipeline(
            VkFormat colorFormat,
            const std::string& vertexShaderPath,
            const std::string& fragmentShaderPath
        );
        /// Calls vkCreateSampler() for the nearest-filter, clamp-to-edge sampler used for every G-buffer binding.
        void createSampler();
        /// Calls vkCreateSampler() for the shadow-map comparison sampler (LESS_OR_EQUAL, linear filtering = 2x2 hardware PCF, white border = unshadowed outside the map).
        void createShadowSampler();

        Device& device;

        std::unique_ptr<DescriptorSetLayout> gBufferSetLayout;
        std::unique_ptr<DescriptorPool> gBufferSetPool; // own pool
        VkDescriptorSet gBufferSet = VK_NULL_HANDLE;

        VkSampler sampler = VK_NULL_HANDLE;
        VkSampler shadowSampler = VK_NULL_HANDLE;
        VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
        std::unique_ptr<Pipeline> pipeline;
    };
}