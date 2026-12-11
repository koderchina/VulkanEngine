#include "ForwardPass.hpp"

namespace
{
    /// Colour attachment whose existing contents are kept (LOAD) and written back (STORE); `clearColor` is unused with LOAD.
    VkRenderingAttachmentInfo colorAttachment(VkImageView view, VkClearColorValue clearColor)
    {
        VkRenderingAttachmentInfo attachment{VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
        attachment.imageView = view;
        attachment.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
        attachment.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
        attachment.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
        attachment.clearValue.color = clearColor;
        return attachment;
    }

    /// Depth attachment whose existing contents are kept (LOAD) for depth testing; the result is discarded (DONT_CARE) afterwards.
    VkRenderingAttachmentInfo depthAttachment(VkImageView view)
    {
        VkRenderingAttachmentInfo attachment{VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO};
        attachment.imageView = view;
        attachment.imageLayout = VK_IMAGE_LAYOUT_DEPTH_ATTACHMENT_OPTIMAL;
        attachment.loadOp = VK_ATTACHMENT_LOAD_OP_LOAD;
        attachment.storeOp = VK_ATTACHMENT_STORE_OP_DONT_CARE;
        attachment.clearValue.depthStencil = {1.0f, 0};
        return attachment;
    }
}

namespace Engine
{
    ForwardPass::ForwardPass(FrameInfo& frameInfo, PointLightRenderSystem& lights)
        : RenderPass("forward", {}, {"hdr", "depth"}),
          frameInfo{frameInfo}, lights{lights}
    {
    }

    void ForwardPass::record(RenderPassContext& ctx)
    {
        // The graph already moved both images into their attachment layouts before calling us.
        const RenderResource& hdr = ctx.get("hdr");
        const RenderResource& depth = ctx.get("depth");

        VkRenderingAttachmentInfo color = colorAttachment(hdr.imageView, {{0.01f, 0.01f, 0.01f, 1.0f}});
        VkRenderingAttachmentInfo depthInfo = depthAttachment(depth.imageView);

        beginDynamicRendering(
            ctx.commandBuffer, 
            {hdr.extent.width, hdr.extent.height},
            1, &color, &depthInfo
        );
        
        // Render semi-transparent objects
        lights.render(frameInfo);
        vkCmdEndRendering(ctx.commandBuffer);
    }
}
