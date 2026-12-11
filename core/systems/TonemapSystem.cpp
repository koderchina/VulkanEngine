#include "TonemapSystem.hpp"

#include <stdexcept>
#include <cassert>

/// Push-constant block of the tonemap fragment shader; the layout must match the `Push` block in tonemap.frag.
struct TonemapPushConstant
{
    /// Linear multiplier applied to the HDR colour before the tonemap curve.
    float exposure;
};

namespace Engine
{
    TonemapSystem::TonemapSystem(
        Device& device, 
        VkFormat colorFormat,
        const DescriptorSetLayout& globalSetLayout,
        const std::string& vertexShaderPath,
        const std::string& fragmentShaderPath
    ) : device{device}
    {
        inputSetLayout = DescriptorSetLayout::Builder(device)
            .addBinding(0, VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, VK_SHADER_STAGE_FRAGMENT_BIT)
            .build();
        
        inputSetPool = DescriptorPool::Builder(device)
            .setMaxSets(1)
            .addPoolSize(VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 1)
            .build();

        createPipelineLayout(globalSetLayout);
        createPipeline(
            colorFormat,
            vertexShaderPath,
            fragmentShaderPath
        );

        createSampler();
    }

    TonemapSystem::~TonemapSystem()
    {
        vkDestroySampler(device.device(), sampler, nullptr);
        vkDestroyPipelineLayout(device.device(), pipelineLayout, nullptr);
    }

    void TonemapSystem::createPipelineLayout(const DescriptorSetLayout& globalSetLayout)
    {
        VkPushConstantRange pushConstantRange{};
        pushConstantRange.stageFlags = VK_SHADER_STAGE_FRAGMENT_BIT;
        pushConstantRange.size = sizeof(TonemapPushConstant);

        VkDescriptorSetLayout layouts[] = {
            globalSetLayout.getDescriptorSetLayout(),
            inputSetLayout->getDescriptorSetLayout()
        };

        VkPipelineLayoutCreateInfo pipelineLayoutInfo{};
        pipelineLayoutInfo.sType = VK_STRUCTURE_TYPE_PIPELINE_LAYOUT_CREATE_INFO;
        pipelineLayoutInfo.setLayoutCount = static_cast<uint32_t>(sizeof(layouts) / sizeof(VkDescriptorSetLayout));
        pipelineLayoutInfo.pSetLayouts = layouts;
        pipelineLayoutInfo.pushConstantRangeCount = 1;
        pipelineLayoutInfo.pPushConstantRanges = &pushConstantRange;

        if (vkCreatePipelineLayout(device.device(), &pipelineLayoutInfo, nullptr, &pipelineLayout) != VK_SUCCESS)
        {
            throw std::runtime_error("Failed to create pipeline layout.");
        }
    }

    void TonemapSystem::createPipeline(
        VkFormat colorFormat,
        const std::string& vertexShaderPath,
        const std::string& fragmentShaderPath
    )
    {
        assert(pipelineLayout != VK_NULL_HANDLE && "Cannot create pipeline before pipeline layout!");

        PipelineConfigInfo pipelineConfig{};
        Pipeline::defaultPipelineConfigInfo(pipelineConfig, {colorFormat}, VK_FORMAT_UNDEFINED);
        pipelineConfig.pipelineLayout = pipelineLayout;
        pipelineConfig.bindingDescriptions.clear();
        pipelineConfig.attributeDescriptions.clear();
        pipelineConfig.depthStencilInfo.depthTestEnable = VK_FALSE;
        pipelineConfig.depthStencilInfo.depthWriteEnable = VK_FALSE;

        pipeline = std::make_unique<Pipeline>(
            device,
            pipelineConfig, 
            vertexShaderPath,
            fragmentShaderPath
        );
    }

    void TonemapSystem::createSampler()
    {
        VkSamplerCreateInfo samplerInfo{};
        samplerInfo.sType = VK_STRUCTURE_TYPE_SAMPLER_CREATE_INFO;
        samplerInfo.minFilter = VK_FILTER_NEAREST;
        samplerInfo.magFilter = VK_FILTER_NEAREST;
        samplerInfo.anisotropyEnable = VK_FALSE;
        samplerInfo.addressModeU = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        samplerInfo.addressModeV = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;
        samplerInfo.addressModeW = VK_SAMPLER_ADDRESS_MODE_CLAMP_TO_EDGE;

        if (vkCreateSampler(device.device(), &samplerInfo, nullptr, &sampler) != VK_SUCCESS)
        {
            throw std::runtime_error("Failed to create image sampler.");
        }
    }

    void TonemapSystem::updateInput(VkImageView inputView)
    {
        VkDescriptorImageInfo info {};
            info.imageView = inputView;
            info.imageLayout = VK_IMAGE_LAYOUT_SHADER_READ_ONLY_OPTIMAL;
            info.sampler = sampler;

        DescriptorWriter writer(*inputSetLayout, *inputSetPool);
        writer.writeImage(0, &info);

        if (inputSet == VK_NULL_HANDLE)
        {
            if (!writer.build(inputSet))
            {
                throw std::runtime_error("Failed to allocate input descriptor set.");
            }
        }
        else
        {
            writer.overwrite(inputSet);
        }

    }

    void TonemapSystem::render(FrameInfo& frameInfo)
    {
        assert(inputSet != VK_NULL_HANDLE && "updateInput() must be called before render()");

        TonemapPushConstant push{};
        push.exposure = frameInfo.exposure;

        vkCmdPushConstants(
            frameInfo.commandBuffer,
            pipelineLayout,
            VK_SHADER_STAGE_FRAGMENT_BIT,
            0,
            sizeof(TonemapPushConstant),
            &push
        );

        pipeline->bind(frameInfo.commandBuffer);

        VkDescriptorSet sets[] = {frameInfo.globalDescriptorSet, inputSet};
        vkCmdBindDescriptorSets(
            frameInfo.commandBuffer,
            VK_PIPELINE_BIND_POINT_GRAPHICS,
            pipelineLayout,
            0, 2, sets, 0, nullptr
        );

        vkCmdDraw(frameInfo.commandBuffer, 3, 1, 0, 0);
    }
}