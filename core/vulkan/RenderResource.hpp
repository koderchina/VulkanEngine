#pragma once

#include <vulkan/vulkan.h>

#include <string>

namespace Engine
{
    /**
     * @brief Describes one image the RenderGraph tracks across passes, by name.
     *
     * Holds raw handles plus the one piece of mutable state the graph needs: `currentLayout`.
     * RenderGraph::execute() compares the layout a pass needs against `currentLayout` to decide
     * whether a vkCmdPipelineBarrier is required, and updates it afterwards.
     *
     * Two kinds exist:
     * - Graph-owned: registered with RenderGraph::addResource() with `name`, `format`, `extent`,
     *   `aspectMask` and `usage` filled in. The graph creates the image, view and memory (so
     *   `memory` becomes non-null), frees them in its destructor and recreates them on resize.
     * - External: an image owned by someone else, such as the swap chain image, passed to
     *   RenderGraph::execute() per frame. `memory` stays VK_NULL_HANDLE, and the graph never frees it.
     */
    struct RenderResource
    {
        /// Human-readable identifier; passes refer to the resource by this name.
        std::string name;

        /// The image handle.
        VkImage image {VK_NULL_HANDLE};
        /// View used for attachments and sampling.
        VkImageView imageView {VK_NULL_HANDLE};
        /// Pixel format; every pipeline that renders into the image must be created with the same format.
        VkFormat format {VK_FORMAT_UNDEFINED};
        /// Size in texels.
        VkExtent3D extent {};
        /// Aspect of the image: colour, or depth for depth targets (the graph picks the attachment layout from it).
        VkImageAspectFlags aspectMask {VK_IMAGE_ASPECT_COLOR_BIT};
        /// How the image will be used (colour/depth attachment, sampled, ...).
        VkImageUsageFlags usage{};
        /// Layout the image is in right now. Every barrier the graph records reads and updates it,
        /// so it carries over between passes (and between frames for graph-owned resources).
        VkImageLayout currentLayout {VK_IMAGE_LAYOUT_UNDEFINED};
        /// Layout the graph leaves the image in once all passes ran (e.g. PRESENT_SRC_KHR).
        /// VK_IMAGE_LAYOUT_UNDEFINED means no requirement: it stays in whatever the last pass used.
        VkImageLayout finalLayout {VK_IMAGE_LAYOUT_UNDEFINED};
        /// Backing memory; non-null only for graph-owned resources, which tells the graph it must free them.
        VkDeviceMemory memory {VK_NULL_HANDLE};
    };
}
