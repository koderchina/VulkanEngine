#pragma once

#include "Window.hpp"
#include "Device.hpp"
#include "Renderer.hpp"
#include "Image.hpp"
#include "Descriptors.hpp"
#include "Scene.hpp"
#include "AssetCache.hpp"
#include "MeshComponent.hpp"
// std
#include <vector>

namespace Engine
{
    /**
     * @brief Top-level owner of the Window/Device/Renderer, the AssetCache and the Scene; run() is the main loop.
     *
     * Wires together every other engine class: Window and Device are
     * constructed first (member init order), then Renderer (which owns the
     * SwapChain). The constructor then creates the AssetCache, fills the Scene,
     * and builds a DescriptorPool used by run() to allocate the per-frame
     * global uniform buffer descriptor sets.
     */
    class Application
    {
    public:
        /// Initial window width in pixels.
        static constexpr int16_t WIDTH = 1920;
        /// Initial window height in pixels.
        static constexpr int16_t HEIGHT = 1080;
        /// Creates the AssetCache, calls loadScene() to populate the Scene, then builds the global DescriptorPool.
        Application();
        ~Application();

        Application (const Application &) = delete;
        Application& operator=(const Application &) = delete;

        /**
         * @brief Builds the frame pipeline, then runs the main loop until the window is closed.
         *
         * Setup creates the per-frame uniform buffers and global descriptor sets, the graph-owned
         * render targets, the render systems and the passes, then compiles the RenderGraph.
         * Each loop iteration polls input, updates the camera and scene, uploads the
         * GlobalUniformBufferObject, records the render graph into the frame's command buffer
         * (Renderer::executeRenderGraph()) and presents the frame.
         * Ends with vkDeviceWaitIdle() so nothing is destroyed while the GPU still uses it.
         */
        void run();
    private:
        /// Creates the scene entities: the sun (DirectionalLightComponent), Sponza (MeshComponent via AssetCache), six orbiting point lights (PointLightComponent + OrbitComponent) and the active camera (CameraComponent).
        void loadScene();

        Window window{WIDTH, HEIGHT, "Vulkan Engine Window"};
        Device device{window};
        Renderer renderer{window, device};

        std::unique_ptr<DescriptorPool> globalPool{};

        std::unique_ptr<AssetCache> assetCache;
        Scene scene;

    };
}
