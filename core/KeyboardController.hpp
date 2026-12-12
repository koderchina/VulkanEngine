#pragma once

#include <TransformComponent.hpp>
#include <Window.hpp>

namespace Engine
{
    /**
     * @brief Polls GLFW keyboard state each frame: free-fly movement of a TransformComponent, exposure adjustment and sun rotation.
     *
     * Holds no Vulkan handles; moveInPlaneXZ(), updateExposure() and updateSunDirection() only call glfwGetKey()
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
            /// Held to rotate the sun one way around the world Z axis.
            int sunRotateNegative = GLFW_KEY_1;
            /// Held to rotate the sun the other way around the world Z axis.
            int sunRotatePositive = GLFW_KEY_2;
            /// Held to rotate the sun one way around the world X axis.
            int sunTiltNegative = GLFW_KEY_3;
            /// Held to rotate the sun the other way around the world X axis.
            int sunTiltPositive = GLFW_KEY_4;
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

        /**
         * @brief Rotates a light direction while a sun key is held, moving the sun across the sky.
         *
         * sunRotateNegative/Positive turn it around the world Z axis, sunTiltNegative/Positive around
         * the world X axis; together they reach any direction. The rotation is applied at `sunSpeed`
         * radians per second, so it is independent of the frame rate.
         * The direction is not clamped and can pass below the horizon.
         * @param window GLFWwindow to poll key state from.
         * @param dt Frame time in seconds.
         * @param direction Light travel direction (e.g. DirectionalLightComponent::direction), rotated in place.
         */
        void updateSunDirection(GLFWwindow *window, float dt, glm::vec3 &direction);

        /// Key bindings; assign a field to rebind an action.
        KeyMappings keys{};
        /// Translation speed in world units per second.
        float moveSpeed{3.0f};
        /// Rotation speed in radians per second.
        float lookSpeed{1.5f};
        /// Sun rotation speed in radians per second.
        float sunSpeed{0.5f};
    private:

    };
}
