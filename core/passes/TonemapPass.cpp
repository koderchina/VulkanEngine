#include "TonemapPass.hpp"

namespace
{
    /// Backbuffer attachment: every pixel is overwritten by the fullscreen triangle, so its old contents are not loaded.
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
    TonemapPass::TonemapPass(FrameInfo& frameInfo, TonemapSystem &tonemapSystem)
        : RenderPass("tonemappass", {"hdr"}, {"backbuffer"}),
        frameInfo{frameInfo}, tonemapSystem{tonemapSystem}
    {
    }

    void TonemapPass::record(RenderPassContext& ctx)
    {
        const RenderResource& backbuffer = ctx.get("backbuffer");

        VkRenderingAttachmentInfo backBufferInfo = createAttachment(backbuffer.imageView);

        beginDynamicRendering(
            ctx.commandBuffer,
            {backbuffer.extent.width, backbuffer.extent.height},
            1, &backBufferInfo, nullptr
        );

        tonemapSystem.render(frameInfo);
        vkCmdEndRendering(ctx.commandBuffer);
    }

    void TonemapPass::onResourcesAllocated(const std::function<const RenderResource&(const std::string&)>& get)
    {
        tonemapSystem.updateInput(get("hdr").imageView);
    }
}