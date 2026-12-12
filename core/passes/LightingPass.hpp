#pragma once

#include "RenderPass.hpp"
#include "FrameInfo.hpp"
#include "LightingSystem.hpp"

namespace Engine
{
    /**
     * @brief Deferred lighting: shades every pixel from the G-buffer with one fullscreen triangle.
     *
     * Inputs "albedo", "normal", "position" and "shadow_sun" (the sun's shadow map); output "hdr".
     * Every pixel is overwritten: pixels with no geometry get the sky colour, the rest are shaded
     * with linear light values that may exceed 1.0 (no clamping or tonemapping happens here).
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
        /// Rewrites the lighting system's set 1 with the newly created G-buffer and shadow-map image views.
        void onResourcesAllocated(const std::function<const RenderResource&(const std::string&)>& get) override;
        /// vkCmdBeginRendering ("hdr", previous contents discarded) -> fullscreen lighting draw -> vkCmdEndRendering.
        void record(RenderPassContext& ctx) override;
    private:
        FrameInfo& frameInfo;
        LightingSystem& lightingSystem;
    };
}