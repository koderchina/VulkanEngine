#pragma once

#include "RenderPass.hpp"
#include "FrameInfo.hpp"
#include "SolidRenderSystem.hpp"
#include "PointLightRenderSystem.hpp"

namespace Engine
{
    /**
     * @brief Draws alpha-blended, emissive geometry (the point-light billboards) over an already lit image.
     *
     * Outputs "hdr" and "depth", both attached with LOAD so their existing contents are kept:
     * the billboards blend over the lit image and are depth-tested against the scene depth.
     * The pass declares no inputs; the graph orders it after whichever passes wrote "hdr" and "depth".
     *
     * Holds references to the render system and FrameInfo, which must outlive every RenderGraph::execute() call.
     */
    class ForwardPass : public RenderPass
    {
    public:
        /**
         * @param frameInfo Per-frame data handed to the render system.
         * @param lights Render system that draws the billboards.
         */
        ForwardPass(FrameInfo& frameInfo, PointLightRenderSystem& lights);

        /// vkCmdBeginRendering ("hdr" + "depth", both LOAD) -> point-light draws -> vkCmdEndRendering.
        void record(RenderPassContext& ctx) override;

    private:
        FrameInfo& frameInfo;
        PointLightRenderSystem& lights;
    };
}
