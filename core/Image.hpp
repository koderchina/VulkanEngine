#pragma once

#include "Device.hpp"
#include "Buffer.hpp"

#include <array>
#include <memory>

namespace Engine
{
    /// Bytes per pixel of the RGBA8 textures this class creates.
    constexpr int bytesPerPixel = 4;

    /**
     * @brief Owns a sampled 2D texture: a VkImage with its memory, a VkImageView and a VkSampler.
     *
     * Textures are created through createImageFromFile() or createSolidColor(), which upload the
     * pixels through a staging buffer and leave the image in SHADER_READ_ONLY_OPTIMAL.
     * The sampler uses linear filtering and repeat addressing and is destroyed with the image.
     */
    class Image
    {
    public:
        /**
         * @brief Creates the VkImage and its memory from `imageInfo`, plus the sampler.
         *
         * The image view is created afterwards by the factory functions.
         * @param device Device the resources are created on.
         * @param imageInfo Fully filled-in image description.
         * @param memoryFlags Required VkMemoryPropertyFlags of the backing allocation.
         */
        Image(Device &device, VkImageCreateInfo imageInfo, VkMemoryPropertyFlags memoryFlags);
        /// Destroys the sampler, image view and image, and frees the image memory.
        ~Image();

        Image(const Image&) = delete;
        Image& operator=(const Image&) = delete;

        /**
         * @brief Loads an image file (decoded to RGBA8 by stb_image) and uploads it as a VK_FORMAT_R8G8B8A8_SRGB texture.
         * @note The format is always _SRGB, which is correct for colour textures but wrong for data textures such as normal or roughness maps.
         * @param device Device the texture is created on.
         * @param path Path to the image file.
         * @return The texture, or nullptr (after printing a message) if the file could not be loaded.
         */
        static std::shared_ptr<Image> createImageFromFile(Device &device, const std::string &path);
        /**
         * @brief Creates a 1x1 R8G8B8A8_SRGB texture, useful as a fallback when a texture file is missing.
         * @param device Device the texture is created on.
         * @param rgba Colour of the single texel; defaults to opaque white.
         */
        static std::shared_ptr<Image> createSolidColor(Device &device, std::array<uint8_t, 4> rgba = {255, 255, 255, 255});

        /// @return The VkImage handle.
        VkImage getImage() {return image;}
        /// @return The VkImageView handle.
        VkImageView getView() {return imageView;}
        /// @return The layout the image is currently in.
        VkImageLayout getLayout() {return currentImageLayout;}
        /// @return The image's VkFormat.
        VkFormat getFormat() {return imageFormat;}
        /// @return The sampler owned by this image.
        VkSampler getSampler() {return imageSampler;}

    private:
        /**
         * @brief Records and submits a one-shot barrier (Device::beginSingleTimeCommands()) that moves the image to `newLayout`, then updates the tracked layout.
         * @param newLayout Layout to move the image to.
         * @param srcMask Access mask of the earlier work that must finish and become visible.
         * @param dstMask Access mask of the later work that waits.
         * @param srcStage Pipeline stage of the earlier work.
         * @param dstStage Pipeline stage of the later work.
         */
        void transitionLayout(
            VkImageLayout newLayout,
            VkAccessFlags srcMask,
            VkAccessFlags dstMask,
            VkPipelineStageFlagBits srcStage,
            VkPipelineStageFlagBits dstStage
        );

        /**
         * @brief Uploads tightly packed RGBA8 pixels and creates the image view.
         *
         * Copies the pixels into a staging buffer, moves the image to TRANSFER_DST_OPTIMAL,
         * copies the buffer into it, then moves it to SHADER_READ_ONLY_OPTIMAL.
         * @param device Device the texture is created on.
         * @param pixels width * height * 4 bytes of RGBA data.
         * @param width Image width in texels.
         * @param height Image height in texels.
         */
        static std::unique_ptr<Image> createFromPixelData(Device &device, void *pixels, int width, int height);

        int imageWidth = 0;
        int imageHeight = 0;
        Device& device;
        VkImage image {VK_NULL_HANDLE};
        VkImageView imageView {VK_NULL_HANDLE};
        VkDeviceMemory memory {VK_NULL_HANDLE};
        VkFormat imageFormat{};
        VkImageLayout currentImageLayout {VK_IMAGE_LAYOUT_UNDEFINED};
        VkExtent3D imageExtent{};
        VkSampler imageSampler{VK_NULL_HANDLE};
    };
}