#include "ShadowSystem.hpp"
#include "MeshComponent.hpp"
#include "Scene.hpp"

#define GLM_FORCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>

#include <cassert>
#include <stdexcept>
#include <vector>

namespace Engine
{
    /// Per-object push-constant block; the layout must match the `Push` block in shadow.vert.
    struct ShadowPushConstantData
    {
        /// Model-to-world matrix of the entity.
        glm::mat4 modelMatrix{1.0f};
    };

    ShadowSystem::ShadowSystem(
        Device &device,
        VkFormat depthFormat,
        const std::string &vertexShaderPath,
        const std::string &fragmentShaderPath,
        VkDescriptorSetLayout globalSetLayout) : device{device}
    {
        createPipelineLayout(globalSetLayout);
        createPipeline(depthFormat, vertexShaderPath, fragmentShaderPath);
    }

    ShadowSystem::~ShadowSystem()
    {
        vkDestroyPipelineLayout(device.device(), pipelineLayout, nullptr);
    }

    void ShadowSystem::createPipelineLayout(VkDescriptorSetLayout globalSetLayout)
    {
        VkPushConstantRange pushConstantRange{};
        pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT;
        pushConstantRange.offset = 0;
        pushConstantRange.size = sizeof(ShadowPushConstantData);

        std::vector<VkDescriptorSetLayout> descriptorSetLayouts{globalSetLayout};

        VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
        pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        pipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(descriptorSetLayouts.size());
        pipelineLayoutInfo.pSetLayouts = descriptorSetLayouts.data();
        pipelineLayoutInfo.pushConstantRangeCount = 1;
        pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;

        if (vkCreatePipelineLayout(device.device(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS)
        {
            throw std::runtime_error("Failed to create pipeline layout.");
        }
    }

    void ShadowSystem::createPipeline(
        VkFormat depthFormat,
        const std::string &vertexShaderPath,
        const std::string &fragmentShaderPath)
    {
        assert(pipelineLayout != nullptr && "Cannot create pipeline before pipeline layout!");

        PipelineConfigInfo pipelineConfig{};
        Pipeline::defaultPipelineConfigInfo(pipelineConfig, {}, depthFormat);
        pipelineConfig.pipelineLayout = pipelineLayout;
        // Depth bias pushes stored depths slightly away from the light (constant + slope-scaled)
        // so a surface does not shadow itself through depth quantization ("shadow acne").
        pipelineConfig.rasterizationInfo.depthBiasEnable = VK_TRUE;
        pipelineConfig.rasterizationInfo.depthBiasSlopeFactor = 1.7f;
        pipelineConfig.rasterizationInfo.depthBiasConstantFactor = 3.0f;

        pipeline = std::make_unique<Pipeline>(
            device,
            pipelineConfig,
            vertexShaderPath,
            fragmentShaderPath
        );
    }

    void ShadowSystem::render(FrameInfo &frameInfo)
    {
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
            ShadowPushConstantData push{};
            push.modelMatrix = e.transform().mat4();

            vkCmdPushConstants(
                frameInfo.commandBuffer,
                pipelineLayout,
                VK_SHADER_STAGE_VERTEX_BIT,
                0,
                sizeof(ShadowPushConstantData),
                &push
            );

            mc.mesh->bind(frameInfo.commandBuffer);

            for (const auto &submesh : mc.mesh->getSubmeshes())
            {
                mc.mesh->drawSubmesh(frameInfo.commandBuffer, submesh);
            }
        });
    }
}
