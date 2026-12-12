#include "LightingPass.hpp"

namespace
{
    /// Colour attachment whose previous contents are discarded (the fullscreen triangle writes every pixel) and stored afterwards.
    VkRenderingAttachmentInfo createAttachment(VkImageView view)
    {
        VkRenderingAttachmentInfo attachment{VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
        attachment.imageView = view;
        attachment.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        attachment.loadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        attachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        return attachment;
    }
}

namespace Engine
{
    LightingPass::LightingPass(FrameInfo& frameInfo, LightingSystem& lightingSystem) 
        : RenderPass("lightpass", {"albedo", "normal", "position", "shadow_sun"}, {"hdr"}),
        frameInfo{frameInfo}, lightingSystem{lightingSystem}
    {
    }

    void LightingPass::record(RenderPassContext& ctx)
    {
        const RenderResource& hdr = ctx.get("hdr");

        VkRenderingAttachmentInfo colorAttachmentInfo = createAttachment(hdr.imageView);

        beginDynamicRendering(
            ctx.commandBuffer,
            {hdr.extent.width, hdr.extent.height},
            1,
            &colorAttachmentInfo,
            nullptr
        );

        lightingSystem.render(frameInfo);
        vkCmdEndRendering(ctx.commandBuffer);
    }

    void LightingPass::onResourcesAllocated(const std::function<const RenderResource&(const std::string&)>& get)
    {
        lightingSystem.updateGBuffer(
            get("albedo").imageView,
            get("normal").imageView,
            get("position").imageView,
            get("shadow_sun").imageView
        );
    }
}