#pragma once
#include "Device.hpp"
#include "Pipeline.hpp"
#include "Descriptors.hpp"
#include "FrameInfo.hpp"

#include <memory>
#include <string>

namespace Engine
{
    class TonemapSystem
    {
    public:
        TonemapSystem(
            Device& device, 
            VkFormat colorFormat, 
            const DescriptorSetLayout& globalSetLayout,
            const std::string& vertexShaderPath,
            const std::string& fragmentShaderPath
        );
        ~TonemapSystem();

        TonemapSystem(const TonemapSystem &) = delete;
        TonemapSystem &operator=(const TonemapSystem &) = delete;

        void updateInput(VkImageView inputView);

        void render(FrameInfo& frameInfo);
    private:
        void createPipelineLayout(const DescriptorSetLayout& globalSetLayout);
        void createPipeline(
            VkFormat colorFormat,
            const std::string& vertexShaderPath,
            const std::string& fragmentShaderPath
        );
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