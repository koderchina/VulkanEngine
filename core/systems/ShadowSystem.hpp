#pragma once

#include "Pipeline.hpp"
#include "Device.hpp"
#include "FrameInfo.hpp"

// std
#include <memory>
#include <string>

namespace Engine
{
    /**
     * @brief Render system that draws the depth of every Entity with a MeshComponent from the sun's point of view.
     *
     * Owns its own VkPipelineLayout and a depth-only Pipeline (no colour attachments) built with
     * the Mesh::Vertex input layout. The vertex shader transforms each vertex by
     * GlobalUniformBufferObject::sunViewProj (set 0) and the per-object model matrix (push
     * constant), so the pass that calls render() must have a single depth attachment of the
     * format the pipeline was built with. Materials are not bound: only depth is written.
     */
    class ShadowSystem
    {
    public:
        /**
         * @brief Calls createPipelineLayout() then createPipeline().
         * @param device Device the pipeline layout/pipeline are created on.
         * @param depthFormat Format of the shadow-map depth attachment.
         * @param vertexShaderPath Path to the compiled vertex shader (.spv).
         * @param fragmentShaderPath Path to the compiled fragment shader (.spv); it writes no outputs.
         * @param globalSetLayout Layout of descriptor set 0 (the global uniform buffer).
         */
        ShadowSystem(
            Device &device,
            VkFormat depthFormat,
            const std::string &vertexShaderPath,
            const std::string &fragmentShaderPath,
            VkDescriptorSetLayout globalSetLayout
        );
        /// Calls vkDestroyPipelineLayout() (the Pipeline member destroys the VkPipeline itself).
        ~ShadowSystem();

        ShadowSystem(const ShadowSystem &) = delete;
        ShadowSystem &operator=(const ShadowSystem &) = delete;

        /// Binds the pipeline and global descriptor set, then for each Entity with a MeshComponent pushes its model matrix, binds the mesh and draws every submesh.
        void render(FrameInfo &frameInfo);
    private:
        /// Calls vkCreatePipelineLayout() with the global set layout plus a vertex-stage push-constant range sized for ShadowPushConstantData.
        void createPipelineLayout(VkDescriptorSetLayout globalSetLayout);
        /// Builds a depth-only PipelineConfigInfo and constructs the Pipeline from the shader pair.
        void createPipeline(VkFormat depthFormat, const std::string &vertexShaderPath, const std::string &fragmentShaderPath);

        Device &device;
        VkPipelineLayout pipelineLayout;
        std::unique_ptr<Pipeline> pipeline;
    };
}
