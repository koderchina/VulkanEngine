#pragma once

#include <TransformComponent.hpp>
#include <Window.hpp>

namespace Engine
{
    /**
     * @brief Polls GLFW keyboard state each frame: free-fly movement of a TransformComponent and exposure adjustment.
     *
     * Holds no Vulkan handles; moveInPlaneXZ() and updateExposure() only call glfwGetKey()
     * and write into the object they are given.
     */
    class KeyboardController
    {
    public:
        /// GLFW key codes (GLFW_KEY_*) mapped to each movement/look action.
        struct KeyMappings
        {
            int moveLeft = GLFW_KEY_A;
            int moveRight = GLFW_KEY_D;
            int moveForward = GLFW_KEY_W;
            int moveBackward = GLFW_KEY_S;
            int moveUp = GLFW_KEY_SPACE;
            int moveDown = GLFW_KEY_LEFT_SHIFT;
            int lookLeft = GLFW_KEY_LEFT;
            int lookRight = GLFW_KEY_RIGHT;
            int lookUp = GLFW_KEY_UP;
            int lookDown = GLFW_KEY_DOWN;
            /// Held to raise exposure.
            int expScaleUp = GLFW_KEY_RIGHT_BRACKET;
            /// Held to lower exposure.
            int expScaleDown = GLFW_KEY_LEFT_BRACKET;
        };

        /**
         * @brief Calls glfwGetKey() for each mapped key and integrates look/move into `transform`.
         * @param window GLFWwindow to poll key state from.
         * @param dt Frame time in seconds, used to scale movement/look speed.
         * @param transform Transform (typically the camera entity's) that is updated.
         */
        void moveInPlaneXZ(GLFWwindow *window, float dt, TransformComponent &transform);
        
        /**
         * @brief Scales `exposure` while an exposure key is held, at a rate independent of the frame rate.
         *
         * Exposure is multiplicative, so it is scaled by a fixed factor per second
         * (EXPOSURE_FACTOR_PER_SECOND in KeyboardController.cpp) instead of a fixed step per frame.
         * @param window GLFWwindow to poll key state from.
         * @param dt Frame time in seconds.
         * @param exposure Value that is scaled in place.
         */
        void updateExposure(GLFWwindow *window, float dt, float &exposure);

        /// Key bindings; assign a field to rebind an action.
        KeyMappings keys{};
        /// Translation speed in world units per second.
        float moveSpeed{3.0f};
        /// Rotation speed in radians per second.
        float lookSpeed{1.5f};
    private:

    };
}
