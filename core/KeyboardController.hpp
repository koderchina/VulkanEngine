#pragma once

#include <TransformComponent.hpp>
#include <Window.hpp>

namespace Engine
{
    /**
     * @brief Polls GLFW keyboard state each frame to move/rotate a TransformComponent (used for free-fly camera movement).
     *
     * Holds no Vulkan handles; moveInPlaneXZ() only calls glfwGetKey() and
     * writes into the target TransformComponent.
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
            int expScaleUp = GLFW_KEY_RIGHT_BRACKET;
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
         * @brief Scales `exposure` while the exposure keys are held, at a rate independent of the frame rate.
         * @param dt Frame time in seconds.
         * @param exposure Value that is scaled in place.
         */
        void updateExposure(GLFWwindow *window, float dt, float &exposure);

        KeyMappings keys{};
        float moveSpeed{3.0f};
        float lookSpeed{1.5f};
    private:

    };
}
