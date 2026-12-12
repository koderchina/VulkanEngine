#include "ShadowPass.hpp"

namespace
{
    /// 1.0 is the far plane, so every fragment passes the LESS depth test against a freshly cleared buffer.
    constexpr VkClearDepthStencilValue DEPTH_CLEAR_VALUE{1.0f, 0};

    /// Depth attachment cleared to DEPTH_CLEAR_VALUE when rendering begins and stored afterwards (later passes sample it).
    VkRenderingAttachmentInfo createDepthAttachment(VkImageView view)
    {
        VkRenderingAttachmentInfo attachment{VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
        attachment.imageView = view;
        attachment.imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL;
        attachment.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
        attachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        attachment.clearValue.depthStencil = DEPTH_CLEAR_VALUE;
        return attachment;
    }
}

namespace Engine
{
    ShadowPass::ShadowPass(FrameInfo& frameInfo, ShadowSystem& shadow)
        : RenderPass("shadow_sun", {}, {"shadow_sun"}),
        frameInfo{frameInfo}, shadow{shadow}
    {
    }

    void ShadowPass::record(RenderPassContext& ctx)
    {
        const RenderResource& shadowMap = ctx.get("shadow_sun");

        VkRenderingAttachmentInfo depthAttachment = createDepthAttachment(shadowMap.imageView);

        // Render area = shadow-map extent; no colour attachments.
        beginDynamicRendering(
            ctx.commandBuffer,
            {shadowMap.extent.width, shadowMap.extent.height},
            0,
            nullptr,
            &depthAttachment
        );

        shadow.render(frameInfo);

        vkCmdEndRendering(ctx.commandBuffer);
    }
}
