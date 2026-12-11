#pragma once

#include "RenderPass.hpp"
#include "FrameInfo.hpp"
#include "LightingSystem.hpp"

namespace Engine
{
    /**
     * @brief Deferred lighting: shades every pixel from the G-buffer with one fullscreen triangle.
     *
     * Inputs "albedo", "normal" and "position"; output "hdr", which is cleared first and receives
     * linear light values that may exceed 1.0 (no clamping or tonemapping happens here).
     *
     * Holds references to the lighting system and FrameInfo, which must outlive every RenderGraph::execute() call.
     */
    class LightingPass : public RenderPass
    {
    public:
        /**
         * @param frameInfo Per-frame data handed to the lighting system.
         * @param lightingSystem System that owns the lighting pipeline and the G-buffer descriptor set.
         */
        LightingPass(FrameInfo& frameInfo, LightingSystem& lightingSystem);
        /// Rewrites the lighting system's G-buffer descriptor set with the newly created image views.
        void onResourcesAllocated(const std::function<const RenderResource&(const std::string&)>& get) override;
        /// vkCmdBeginRendering ("hdr", cleared) -> fullscreen lighting draw -> vkCmdEndRendering.
        void record(RenderPassContext& ctx) override;
    private:
        FrameInfo& frameInfo;
        LightingSystem& lightingSystem;
    };
}