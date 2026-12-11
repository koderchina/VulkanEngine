#pragma once

#include "RenderPass.hpp"
#include "SolidRenderSystem.hpp"
#include "FrameInfo.hpp"

namespace Engine
{
    /**
     * @brief Geometry pass of a deferred renderer: draws every MeshComponent into the G-buffer.
     *
     * Outputs "albedo" (shader output location 0), "normal" (1), "position" (2) and "depth".
     * All four are cleared when the pass starts. Normal and position are cleared to alpha 0 and
     * written with alpha 1 wherever geometry is drawn, so later passes can tell background pixels apart.
     * The pass declares no inputs.
     *
     * Holds references to the render system and FrameInfo, which must outlive every RenderGraph::execute() call.
     */
    class GBufferPass : public RenderPass
    {
    public:
        /**
         * @param frameInfo Per-frame data handed to the render system.
         * @param solid Render system that draws the meshes.
         */
        GBufferPass(FrameInfo& frameInfo, SolidRenderSystem& solid);

        /// vkCmdBeginRendering (3 colour attachments + depth, all cleared) -> mesh draws -> vkCmdEndRendering.
        void record(RenderPassContext& ctx) override;
    private:
        FrameInfo& frameInfo;
        SolidRenderSystem &solid;
    };
}