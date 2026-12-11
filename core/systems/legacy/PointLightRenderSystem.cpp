#include "PointLightRenderSystem.hpp"
#include "PointLightComponent.hpp"
#include "Scene.hpp"

#define GLM_FROCE_RADIANS
#define GLM_FORCE_DEPTH_ZERO_TO_ONE
#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>

#include <algorithm>
#include <vector>

namespace Engine
{
    /// Per-light push-constant block; the layout must match the `Push` block in point_light.vert/frag.
    struct PointLightPushConstant
    {
        /// World-space centre of the billboard (w = 1).
        glm::vec4 position{};
        /// Light colour in rgb, intensity in w.
        glm::vec4 color{};
        /// Billboard radius in world units.
        float radius;
    };

    PointLightRenderSystem::PointLightRenderSystem(Device &device, VkFormat colorFormat, VkFormat depthFormat, VkDescriptorSetLayout globalSetLayout)
        : device{device}
    {
        createPipelineLayout(globalSetLayout);
        createPipeline(colorFormat, depthFormat);
    }

    PointLightRenderSystem::~PointLightRenderSystem()
    {
        vkDestroyPipelineLayout(device.device(), pipelineLayout, nullptr);
    }

    void PointLightRenderSystem::createPipelineLayout(VkDescriptorSetLayout globalSetLayout)
    {
        VkPushConstantRange pushConstantRange{};
        pushConstantRange.stageFlags = VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT;
        pushConstantRange.offset = 0;
        pushConstantRange.size = sizeof(PointLightPushConstant);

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

    void PointLightRenderSystem::createPipeline(VkFormat colorFormat, VkFormat depthFormat)
    {
        assert(pipelineLayout != nullptr && "Cannot create pipeline before pipeline layout!");

        PipelineConfigInfo pipelineConfig{};
        std::vector<VkFormat> formats{colorFormat};
        Pipeline::defaultPipelineConfigInfo(pipelineConfig, formats, depthFormat);
        Pipeline::enableAlphaBlending(pipelineConfig);
        // Special case
        pipelineConfig.bindingDescriptions.clear();
        pipelineConfig.attributeDescriptions.clear();
    
        pipelineConfig.pipelineLayout = pipelineLayout;
        pipeline = std::make_unique<Pipeline>(
            device, 
            pipelineConfig, 
            "./shaders/point_light.vert.spv", 
            "./shaders/point_light.frag.spv"
        );
    }

    void PointLightRenderSystem::update(FrameInfo &frameInfo, GlobalUniformBufferObject &ubo)
    {
        int lightIndex = 0;
        frameInfo.scene.forEach<PointLightComponent>([&](Entity &e, PointLightComponent &light)
        {
            // pointLights is a fixed array of MAX_LIGHTS entries
            if (lightIndex >= MAX_LIGHTS)
            {
                return;
            }

            ubo.pointLights[lightIndex].position = glm::vec4(e.transform().translation, 1.f);
            ubo.pointLights[lightIndex].color = glm::vec4(light.color, light.intensity);

            ++lightIndex;
        });

        ubo.numLights = lightIndex;
    }

    void PointLightRenderSystem::render(FrameInfo &frameInfo)
    {
        // Collect (distance^2 to camera, entity). A vector keeps lights at equal distance.
        std::vector<std::pair<float, Entity *>> sorted;
        frameInfo.scene.forEach<PointLightComponent>([&](Entity &e, PointLightComponent &)
        {
            auto offset = frameInfo.camera->getPosition() - e.transform().translation;
            sorted.emplace_back(glm::dot(offset, offset), &e);
        });
        // Farthest first, so nearer billboards blend over them
        std::sort(sorted.begin(), sorted.end(),
            [](const auto &a, const auto &b) { return a.first > b.first; });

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
            nullptr
        );

        for (auto &entry : sorted)
        {
            Entity *e = entry.second;
            auto *light = e->getComponent<PointLightComponent>();

            PointLightPushConstant push{};
            push.position = glm::vec4(e->transform().translation, 1.0f);
            push.color = glm::vec4(light->color, light->intensity);
            push.radius = light->radius;

            vkCmdPushConstants(frameInfo.commandBuffer, 
                pipelineLayout, 
                VK_SHADER_STAGE_VERTEX_BIT | VK_SHADER_STAGE_FRAGMENT_BIT,
                0, sizeof(PointLightPushConstant),
                (void *)(&push)
            );

            vkCmdDraw(frameInfo.commandBuffer, 6, 1, 0, 0);
        }
    }
}
