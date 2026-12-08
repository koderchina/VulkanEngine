#pragma once

#include "TransformComponent.hpp"
#include "Window.hpp"

namespace Engine
{
    /**
     * @brief Tracks GLFW cursor delta to rotate a TransformComponent (mouse-look for the free-fly camera).
     *
     * Holds no Vulkan handles; uses glfwSetInputMode()/glfwGetCursorPos() only.
     */
    class MouseController
    {
    public:
        /**
         * @brief Disables and recenters the cursor (glfwSetInputMode(GLFW_CURSOR_DISABLED)) and enables raw motion if supported.
         * @param window GLFWwindow to capture the cursor on.
         */
        MouseController(GLFWwindow *window);
        /**
         * @brief Reads the cursor delta since the last call (glfwGetCursorPos()) and applies it to `transform`'s rotation.
         * @param dt Frame time in seconds (currently unused in the rotation math, kept for API symmetry with KeyboardController).
         * @param transform Transform (typically the camera entity's) that is updated.
         */
        void move(float dt, TransformComponent &transform);
    private:

        GLFWwindow *window;
        float lookSpeed{0.005f};
        double lastX{0.0};
        double lastY{0.0};
        bool firstMouse{true};
    };
}
