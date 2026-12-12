#pragma once

#include "RenderPass.hpp"
#include "ShadowSystem.hpp"
#include "FrameInfo.hpp"

namespace Engine
{
    /**
     * @brief Renders the scene's depth from the sun into the "shadow_sun" shadow map.
     *
     * Outputs "shadow_sun" (depth only, no colour attachments), cleared to 1.0 when the pass
     * starts. The render area is the shadow map's own extent, not the screen's. The pass
     * declares no inputs; passes that sample "shadow_sun" list it as an input.
     *
     * Holds references to the render system and FrameInfo, which must outlive every RenderGraph::execute() call.
     */
    class ShadowPass : public RenderPass
    {
    public:
        /**
         * @param frameInfo Per-frame data handed to the render system.
         * @param shadow Render system that draws the meshes' depth.
         */
        ShadowPass(FrameInfo& frameInfo, ShadowSystem& shadow);

        /// vkCmdBeginRendering (depth attachment only, cleared) -> mesh depth draws -> vkCmdEndRendering.
        void record(RenderPassContext& ctx) override;
    private:
        FrameInfo& frameInfo;
        ShadowSystem& shadow;
    };
}
