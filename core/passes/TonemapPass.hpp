#pragma once

#include "RenderPass.hpp"
#include "FrameInfo.hpp"
#include "TonemapSystem.hpp"

namespace Engine
{
    class TonemapPass : public RenderPass
    {
    public:
        TonemapPass(FrameInfo& frameInfo, TonemapSystem& tonemapSystem);
        void onResourcesAllocated(const std::function<const RenderResource&(const std::string&)>& get) override;
        void record(RenderPassContext& ctx) override;
    private:
        FrameInfo& frameInfo;
        TonemapSystem& tonemapSystem;
    };
}