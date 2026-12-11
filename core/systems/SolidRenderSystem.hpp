#pragma once

#include "Pipeline.hpp"
#include "Device.hpp"
#include "FrameInfo.hpp"

// std
#include <memory>
#include <vector>
#include <stdexcept>
#include <array>

namespace Engine
{
    /**
     * @brief Render system that draws every Entity with a MeshComponent, binding each submesh's Material at set 1.
     *
     * Owns its own VkPipelineLayout and Pipeline, built from the given vertex/fragment SPIR-V
     * using the Mesh::Vertex input layout. The pipeline has one colour attachment per entry of
     * the format list it was built with, plus depth, so the attached targets of the pass that
     * calls render() must match it in count, order and format.
     * Per-object model/normal matrices are pushed via vkCmdPushConstants() (128 bytes, the
     * guaranteed minimum push-constant size), so any additional per-object or per-material data
     * has to go through descriptors.
     */
    class SolidRenderSystem
    {
    public:
        /**
         * @brief Calls createPipelineLayout() then createPipeline().
         * @param device Device the pipeline layout/pipeline are created on.
         * @param colorFormats Formats of the colour attachments, in shader output location order.
         * @param vertexShaderPath Path to the compiled vertex shader (.spv).
         * @param fragmentShaderPath Path to the compiled fragment shader (.spv).
         * @param depthFormat Format of the depth attachment.
         * @param layouts Descriptor set layouts in set order: set 0 is the global uniform buffer, set 1 the material.
         */
        SolidRenderSystem(
            Device &device,
            std::vector<VkFormat> colorFormats, 
            const std::string vertexShaderPath,
            const std::string fragmentShaderPath,
            VkFormat depthFormat, 
            std::vector<VkDescriptorSetLayout> &layouts
        );
        /// Calls vkDestroyPipelineLayout() (the Pipeline member destroys the VkPipeline itself).
        ~SolidRenderSystem();

        SolidRenderSystem (const SolidRenderSystem &) = delete;
        SolidRenderSystem& operator=(const SolidRenderSystem &) = delete;

        /// Binds the pipeline and global descriptor set, then for each Entity with a MeshComponent pushes its model/normal matrices, binds the mesh and draws each submesh with its material's descriptor set.
        void render(FrameInfo &frameInfo);
    private:
        /// Calls vkCreatePipelineLayout() with `layouts` plus a vertex+fragment push-constant range sized for SimplePushConstantData.
        void createPipelineLayout(std::vector<VkDescriptorSetLayout> &layouts);
        /// Builds a default PipelineConfigInfo for the given attachment formats and constructs the Pipeline from the shader pair.
        void createPipeline(std::vector<VkFormat>& colorFormat, VkFormat depthFormat, const std::string vertexShaderPath, const std::string fragmentShaderPath);

        Device &device;
        // This lets us create a new swap chain just by creating a new swapChain object
        VkPipelineLayout pipelineLayout;
        std::unique_ptr<Pipeline> pipeline;
    };
}
