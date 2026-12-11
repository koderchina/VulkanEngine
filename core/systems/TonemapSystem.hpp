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
     * @brief Fullscreen-triangle pipeline that reads one HDR image and maps it to displayable colour.
     *
     * Descriptor set 0 is the global uniform buffer; set 1 holds the input image as a combined
     * image sampler at binding 0. The exposure is pushed as a 4-byte float push constant to the
     * fragment stage on every render() call, taken from FrameInfo::exposure.
     * Owns the set layout, a private descriptor pool, the sampler (nearest filtering, clamp to edge),
     * the pipeline layout and the pipeline. The pipeline has no vertex input and no depth attachment.
     */
    class TonemapSystem
    {
    public:
        /**
         * @param device Device the resources are created on.
         * @param colorFormat Format of the colour attachment the pipeline renders into; it must equal the format of the target the owning pass attaches.
         * @param globalSetLayout Layout of set 0 (the global uniform buffer).
         * @param vertexShaderPath Path to the compiled fullscreen vertex shader (.spv).
         * @param fragmentShaderPath Path to the compiled tonemap fragment shader (.spv).
         */
        TonemapSystem(
            Device& device,
            VkFormat colorFormat,
            const DescriptorSetLayout& globalSetLayout,
            const std::string& vertexShaderPath,
            const std::string& fragmentShaderPath
        );
        /// Destroys the sampler and the pipeline layout (the other members clean up themselves).
        ~TonemapSystem();

        TonemapSystem(const TonemapSystem &) = delete;
        TonemapSystem &operator=(const TonemapSystem &) = delete;

        /**
         * @brief Points set 1 at the given image view; allocates the set on the first call and overwrites it afterwards.
         *
         * Call it again whenever the image is recreated (e.g. after a resize). The view is
         * expected to be in SHADER_READ_ONLY_OPTIMAL when render() executes.
         * @param inputView View of the image to tonemap.
         */
        void updateInput(VkImageView inputView);

        /**
         * @brief Pushes the exposure, binds the pipeline and descriptor sets 0 and 1, then draws the fullscreen triangle (vkCmdDraw with 3 vertices).
         * @note updateInput() must have been called first.
         * @param frameInfo Provides the command buffer, the global descriptor set and the exposure.
         */
        void render(FrameInfo& frameInfo);
    private:
        /// Calls vkCreatePipelineLayout() with the global set, the input set and a fragment-stage push-constant range for the exposure.
        void createPipelineLayout(const DescriptorSetLayout& globalSetLayout);
        /// Builds the fullscreen pipeline: no vertex input, depth test and write disabled.
        void createPipeline(
            VkFormat colorFormat,
            const std::string& vertexShaderPath,
            const std::string& fragmentShaderPath
        );
        /// Calls vkCreateSampler() for the nearest-filter, clamp-to-edge sampler used for the input image.
        void createSampler();

        Device& device;
        
        std::unique_ptr<DescriptorSetLayout> inputSetLayout;
        std::unique_ptr<DescriptorPool> inputSetPool; // own pool
        VkDescriptorSet inputSet = VK_NULL_HANDLE;

        VkSampler sampler = VK_NULL_HANDLE;
        VkPipelineLayout pipelineLayout = VK_NULL_HANDLE;
        std::unique_ptr<Pipeline> pipeline;
    };
}