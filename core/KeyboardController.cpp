#include "KeyboardController.hpp"

#include <glm/gtc/matrix_transform.hpp>

#include <cmath>

namespace Engine
{
    void KeyboardController::moveInPlaneXZ(GLFWwindow *window, float dt, TransformComponent &transform)
    {
        glm::vec3 rotate{0.0f};
        if (glfwGetKey(window, keys.lookRight) == GLFW_PRESS)
        {
            rotate.y += 1.0f;
        }
        if (glfwGetKey(window, keys.lookLeft) == GLFW_PRESS)
        {
            rotate.y -= 1.0f;
        }
        if (glfwGetKey(window, keys.lookUp) == GLFW_PRESS)
        {
            rotate.x += 1.0f;
        }
        if (glfwGetKey(window, keys.lookDown) == GLFW_PRESS)
        {
            rotate.x -= 1.0f;
        }

        if (glm::dot(rotate, rotate) > std::numeric_limits<float>::epsilon())
        {
            transform.rotation += lookSpeed * dt * glm::normalize(rotate);
        }

        transform.rotation.x = glm::clamp(transform.rotation.x, -1.5f, 1.5f);
        transform.rotation.y = glm::mod(transform.rotation.y, glm::two_pi<float>());

        float yaw = transform.rotation.y;
        const glm::vec3 fwdDir{sin(yaw), 0.0f, cos(yaw)};
        const glm::vec3 rightDir{fwdDir.z, 0.0f, -fwdDir.x};
        const glm::vec3 upDir{0.0f, -1.0f, 0.0f};

        glm::vec3 moveDir{0.0f};

        if(glfwGetKey(window, keys.moveForward) == GLFW_PRESS)
        {
            moveDir += fwdDir;
        }
        if (glfwGetKey(window, keys.moveBackward) == GLFW_PRESS)
        {
            moveDir -= fwdDir;
        }
        if (glfwGetKey(window, keys.moveRight) == GLFW_PRESS)
        {
            moveDir += rightDir;
        }
        if (glfwGetKey(window, keys.moveLeft) == GLFW_PRESS)
        {
            moveDir -= rightDir;
        }
        if (glfwGetKey(window, keys.moveUp) == GLFW_PRESS)
        {
            moveDir += upDir;
        }
        if (glfwGetKey(window, keys.moveDown) == GLFW_PRESS)
        {
            moveDir -= upDir;
        }

        if (glm::dot(moveDir, moveDir) > std::numeric_limits<float>::epsilon())
        {
            transform.translation += moveSpeed * dt * glm::normalize(moveDir);
        }
    }

    void KeyboardController::updateExposure(GLFWwindow *window, float dt, float &exposure)
    {
        // Exposure is multiplicative: holding a key scales it by this factor per second.
        constexpr float EXPOSURE_FACTOR_PER_SECOND = 1.5f;
        const float scale = std::pow(EXPOSURE_FACTOR_PER_SECOND, dt);

        if (glfwGetKey(window, keys.expScaleUp) == GLFW_PRESS)
        {
            exposure *= scale;
        }
        if (glfwGetKey(window, keys.expScaleDown) == GLFW_PRESS)
        {
            exposure /= scale;
        }
    }

    void KeyboardController::updateSunDirection(GLFWwindow *window, float dt, glm::vec3 &direction)
    {
        float turnZ = 0.0f;
        if (glfwGetKey(window, keys.sunRotatePositive) == GLFW_PRESS)
        {
            turnZ += 1.0f;
        }
        if (glfwGetKey(window, keys.sunRotateNegative) == GLFW_PRESS)
        {
            turnZ -= 1.0f;
        }

        float turnX = 0.0f;
        if (glfwGetKey(window, keys.sunTiltPositive) == GLFW_PRESS)
        {
            turnX += 1.0f;
        }
        if (glfwGetKey(window, keys.sunTiltNegative) == GLFW_PRESS)
        {
            turnX -= 1.0f;
        }

        if (turnZ == 0.0f && turnX == 0.0f)
        {
            return;
        }

        glm::mat4 rotation{1.0f};
        rotation = glm::rotate(rotation, turnZ * sunSpeed * dt, glm::vec3{0.0f, 0.0f, 1.0f});
        rotation = glm::rotate(rotation, turnX * sunSpeed * dt, glm::vec3{1.0f, 0.0f, 0.0f});
        direction = glm::vec3(rotation * glm::vec4(direction, 0.0f)); // w = 0: a direction, translation-free
    }
}