#pragma once

#include "FrameInfo.hpp"
#include "SolidRenderSystem.hpp"
#include "RenderPass.hpp"
namespace Engine
{
    /**
     * @brief Single-pass forward rendering: draws every MeshComponent straight into the swap chain image.
     *
     * Outputs "backbuffer" and "depth", both cleared when the pass starts. The render system's
     * pipeline must therefore be built with the swap chain colour format and a single colour attachment.
     */
    class SolidPass : public RenderPass
    {
    public:
        /**
         * @param frameInfo Per-frame data handed to the render system.
         * @param solid Render system that draws the meshes.
         */
        SolidPass(FrameInfo& frameInfo, SolidRenderSystem& solid);

        /// vkCmdBeginRendering ("backbuffer" + "depth", both cleared) -> mesh draws -> vkCmdEndRendering.
        void record(RenderPassContext& ctx) override;
    private:
        FrameInfo& frameInfo;
        SolidRenderSystem& solid;
    };
}