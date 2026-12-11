#pragma once

#include "RenderPass.hpp"
#include "FrameInfo.hpp"
#include "TonemapSystem.hpp"

namespace Engine
{
    /**
     * @brief Converts the linear HDR image into displayable colour and writes it to the swap chain image.
     *
     * Input "hdr"; output "backbuffer". The backbuffer is not a graph-owned image: the Renderer
     * supplies the current swap chain image every frame, so its format is the swap chain's
     * (an _SRGB format encodes gamma on store, which is why the shader outputs linear colour).
     * Every pixel is overwritten, so the previous contents are not loaded.
     *
     * Holds references to the tonemap system and FrameInfo, which must outlive every RenderGraph::execute() call.
     */
    class TonemapPass : public RenderPass
    {
    public:
        /**
         * @param frameInfo Per-frame data; provides the exposure pushed to the shader.
         * @param tonemapSystem System that owns the tonemap pipeline and its input descriptor set.
         */
        TonemapPass(FrameInfo& frameInfo, TonemapSystem& tonemapSystem);
        /// Rewrites the tonemap system's input descriptor set with the newly created "hdr" image view.
        void onResourcesAllocated(const std::function<const RenderResource&(const std::string&)>& get) override;
        /// vkCmdBeginRendering ("backbuffer") -> fullscreen tonemap draw -> vkCmdEndRendering.
        void record(RenderPassContext& ctx) override;
    private:
        FrameInfo& frameInfo;
        TonemapSystem& tonemapSystem;
    };
}