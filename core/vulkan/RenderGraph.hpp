#pragma once

#include "Device.hpp"
#include "RenderResource.hpp"
#include "RenderPass.hpp"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

namespace Engine
{
    /// Visit state of a pass during the depth-first topological sort in RenderGraph::compile().
    enum NodeStatus
    {
        UNVISITED, ///< Not reached yet.
        VISITING,  ///< On the current DFS path; reaching it again means the graph has a cycle.
        VISITED    ///< Fully processed and already placed in the execution order.
    };

    /**
     * @brief Owns named render targets and render passes, orders the passes and records them with the barriers between them.
     *
     * Usage: register resources with addResource(), add passes with addPass(), call compile() once,
     * then call execute() every frame while a command buffer is recording.
     *
     * Passes declare the resources they sample (inputs) and render into (outputs). From those the
     * graph derives the execution order and, before each pass runs, records the image barriers that
     * move every input to SHADER_READ_ONLY_OPTIMAL and every output to its attachment layout.
     * A pass's record() therefore never records barriers itself.
     */
    class RenderGraph
    {
    public:
        /// @param device Device the images are created on.
        explicit RenderGraph(Device &device);
        /// Frees the images, views and memory of every resource the graph allocated itself.
        ~RenderGraph();

        /**
         * @brief Registers a graph-owned image under `resource.name` (replacing an earlier one with that name).
         *
         * The image itself is created by compile() or resizeResources().
         * @param resource Description of the image: name, format, extent, aspect and usage must be filled in.
         */
        void addResource(RenderResource resource);
        /**
         * @brief Takes ownership of a pass.
         *
         * Dependencies are derived in the order passes are added: a pass depends on the most recently
         * added earlier pass that wrote any resource it reads or writes. So passes that touch the
         * same resource run in the order they were added.
         * @param renderPass The pass to add.
         */
        void addPass(std::unique_ptr<RenderPass> renderPass);
        /**
         * @brief Finalises the graph; call once after all resources and passes were added.
         *
         * Builds the dependency graph from the passes' inputs and outputs, sorts it topologically
         * (throws std::runtime_error if it contains a cycle), allocates every graph-owned image and
         * calls RenderPass::onResourcesAllocated() on every pass.
         */
        void compile();
        /**
         * @brief Records every pass, in execution order, into `commandBuffer`.
         *
         * Before each pass the inputs and outputs are transitioned as described in the class
         * documentation. Afterwards every resource that has a `finalLayout` is moved into it.
         * @param commandBuffer Command buffer that is currently recording.
         * @param frameResources Per-frame resources not owned by the graph (e.g. the swap chain image); looked up before the graph's own resources.
         */
        void execute(VkCommandBuffer& commandBuffer, std::unordered_map<std::string, RenderResource>& frameResources);

        /**
         * @brief Frees and reallocates each named resource at its new extent, then notifies every pass.
         *
         * Used when the render targets must follow a changed window size. Resources not named
         * here are left untouched; names the graph does not know are ignored.
         * @param newExtents New extent per resource name.
         */
        void resizeResources(const std::unordered_map<std::string, VkExtent3D> &newExtents);

        /// @return The graph-owned resource with that name, or nullptr if there is none.
        RenderResource* getResource(const std::string& name)
        {
            auto it = resources.find(name);
            if (it != resources.end())
            {
                return &it->second;
            }
            else
            {
                return nullptr;
            }
        }

    private:
        
        /// Calls RenderPass::onResourcesAllocated() on every pass so they can refresh anything holding image views.
        void notifyResourcesAllocated();

        /**
         * @brief Depth-first step of the topological sort: visits the node's dependencies first, then appends the node to `order`.
         * @param node Index of the pass to visit.
         * @param dependencies For each pass, the passes that must run before it.
         * @param status Visit state per pass, updated in place; revisiting a VISITING node throws (cycle).
         * @param order Execution order being built.
         */
        void visitNode(uint32_t node,
            std::vector<std::vector<uint32_t>> &dependencies,
            std::vector<NodeStatus> &status,
            std::vector<uint32_t> &order
        );

        /// Creates the image, memory and view of every graph-owned resource that has none yet.
        void allocateResources();

        /// Looks the name up in frameResources first, then in the graph-owned resources; throws if neither has it.
        RenderResource& findResource(const std::string& name,
                                     std::unordered_map<std::string, RenderResource>& frameResources);
        /// Records a vkCmdPipelineBarrier moving `resource` from currentLayout to newLayout, then updates currentLayout.
        void transitionImage(VkCommandBuffer commandBuffer, RenderResource& resource, VkImageLayout newLayout);

        std::unordered_map<std::string, RenderResource> resources;
        // unique_ptr: RenderPass is a base class, storing it by value would slice off the subclass.
        std::vector<std::unique_ptr<RenderPass>> renderPasses;
        std::vector<uint32_t> executionOrder;

        Device& device;
    };
}