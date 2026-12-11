#include "SolidRenderSystem.hpp"
#include "MeshComponent.hpp"
#include "Scene.hpp"

#define GLM_FROCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

namespace Engine
{
    /// Per-object push-constant block; the layout must match the `Push` block in the vertex shader.
    struct SimplePushConstantData
    {
        /// Model-to-world matrix of the entity.
        glm::mat4 modelMatrix{1.0f};
        /// Matrix that transforms normals into world space (inverse transpose of the model matrix's rotation/scale part).
        glm::mat4 normalMatrix{1.0f};
    };

    SolidRenderSystem::SolidRenderSystem(
        Device &device, 
        std::vector<VkFormat> colorFormats,
        const std::string vertexShaderPath,
        const std::string fragmentShaderPath,
        VkFormat depthFormat, 
        std::vector<VkDescriptorSetLayout> &layouts) : device{device}
    {
        createPipelineLayout(layouts);
        createPipeline(colorFormats, depthFormat, vertexShaderPath, fragmentShaderPath);
    }

    SolidRenderSystem::~SolidRenderSystem()
    {
        vkDestroyPipelineLayout(device.device(), pipelineLayout, nullptr);
    }

    void SolidRenderSystem::createPipelineLayout(std::vector<VkDescriptorSetLayout> &layouts)
    {
        VkPushConstantRange pushConstantRange{};
        pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        pushConstantRange.size = sizeof(SimplePushConstantData);

        VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
        pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        pipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(layouts.size());
        pipelineLayoutInfo.pSetLayouts = layouts.data();
        pipelineLayoutInfo.pushConstantRangeCount = 1;
        pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;

        if (vkCreatePipelineLayout(device.device(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS)
        {
            throw std::runtime_error("Failed to create pipeline layout.");
        }
    }

    void SolidRenderSystem::createPipeline(
        std::vector<VkFormat>& colorFormats, 
        VkFormat depthFormat, 
        const std::string vertexShaderPath, 
        const std::string fragmentShaderPath
    )
    {
        assert(pipelineLayout != nullptr && "Cannot create pipeline before pipeline layout!");

        PipelineConfigInfo pipelineConfig{};
        std::vector<VkFormat> formats = colorFormats;
        Pipeline::defaultPipelineConfigInfo(pipelineConfig, formats, depthFormat);
        pipelineConfig.pipelineLayout = pipelineLayout;
        pipeline = std::make_unique<Pipeline>(
            device, 
            pipelineConfig, 
            vertexShaderPath, 
            fragmentShaderPath
        );
    }

    void SolidRenderSystem::render(FrameInfo &frameInfo)
    {
        // render
        // vkCmdBindPipeline: use this pipeline
        pipeline->bind(frameInfo.commandBuffer);

        vkCmdBindDescriptorSets(
            frameInfo.commandBuffer, 
            VK_PIPELINE_BIND_POINT_GRAPHICS, 
            pipelineLayout, 
            0, 1, 
            &frameInfo.globalDescriptorSet, 
            0, 
            nullptr);

        frameInfo.scene.forEach<MeshComponent>([&](Entity &e, MeshComponent &mc)
        {
            SimplePushConstantData push{};
            push.modelMatrix = e.transform().mat4();
            push.normalMatrix = e.transform().normalMatrix();

            vkCmdPushConstants(
                frameInfo.commandBuffer, 
                pipelineLayout, 
                VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT, 
                0, 
                sizeof(SimplePushConstantData), 
                &push
            );

            mc.mesh->bind(frameInfo.commandBuffer);

            for (const auto &submesh : mc.mesh->getSubmeshes())
            {
                VkDescriptorSet set = mc.materials[submesh.materialSlot]->getDescriptorSet();
                vkCmdBindDescriptorSets(
                    frameInfo.commandBuffer,
                    VK_PIPELINE_BIND_POINT_GRAPHICS,
                    pipelineLayout,
                    1, 1,
                    &set,
                    0,
                    nullptr
                );

                mc.mesh->drawSubmesh(frameInfo.commandBuffer, submesh);
            }
        });
    }
}
