#pragma once

#include "CameraComponent.hpp"

#include <vulkan/vulkan.h>

/// Capacity of GlobalUniformBufferObject::pointLights; the shaders declare the same array size.
#define MAX_LIGHTS 10

namespace Engine
{
    class Scene; // FrameInfo only holds a reference; users that call into it include Scene.hpp

    /// Single point light entry inside GlobalUniformBufferObject's fixed-size light array.
    struct PointLight
    {
        glm::vec4 position{}; // ignore w
        glm::vec4 color{}; // w is intensity
    };

    /**
     * @brief Layout of the per-frame uniform buffer bound at descriptor set 0, binding 0.
     *
     * One instance of this struct is memcpy'd (via Buffer::writeToBuffer()) into the mapped
     * uniform buffer each frame. Its field order and alignment must match the
     * `GlobalUniformBufferObject` block (instance name `ubo`) in shaders/common.glsl exactly,
     * using std140 rules: every vec4/mat4 starts on a 16-byte boundary. glm does not insert
     * that padding, so new vec4/mat4 fields go before the trailing `numLights`. Any change
     * here must be mirrored in common.glsl.
     */
    struct GlobalUniformBufferObject
    {
        /// Camera projection matrix.
        glm::mat4 projection{1.0f};
        /// Camera view matrix.
        glm::mat4 view{1.0f};
        /// Inverse of the view matrix; the camera's world position is its last column.
        glm::mat4 inverseView{1.0f};
        /// Ambient light: colour in rgb, intensity in w (`ambientLightColor` in GLSL).
        glm::vec4 ambientColor{1.0f, 1.0f, 1.0f, 0.12f};
        /// Normalized world-space direction the sunlight travels in xyz; w = 0. All zero when the scene has no sun.
        glm::vec4 sunDirection{0.0f};
        /// Sun colour in rgb, intensity in w.
        glm::vec4 sunColor{0.0f};
        /// Sun's orthographic projection * view; maps world space into the sun shadow map's clip space.
        glm::mat4 sunViewProj{1.0f};
        /// Fixed-size light array; only the first `numLights` entries are valid.
        PointLight pointLights[MAX_LIGHTS] = {};
        /// Number of valid entries in `pointLights`.
        int numLights = 0;
    };

    /**
     * @brief Bundle of everything a render system needs to record its draw calls for the current frame.
     *
     * Created once and passed by reference to the passes and render systems; the per-frame
     * fields are overwritten at the start of every frame.
     */
    struct FrameInfo
    {
        /// Index of the current frame-in-flight (see Renderer::getFrameIndex()), for per-frame resources.
        int FrameIndex;
        /// Duration of the previous frame in seconds.
        float frameTime;
        /// Linear multiplier applied to the HDR image before tonemapping; larger values brighten the image.
        float exposure;
        /// Command buffer of the frame being recorded; only valid between Renderer::beginFrame() and endFrame().
        VkCommandBuffer commandBuffer;
        /// Active camera (non-owning).
        CameraComponent *camera;
        /// Set 0: this frame's GlobalUniformBufferObject. Pipeline layouts bind it at set 0.
        VkDescriptorSet globalDescriptorSet;
        /// The scene whose entities the render systems iterate.
        Scene& scene;
    };
}
