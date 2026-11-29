#include <Engine/Renderer/Camera.hpp>

#include <glm/gtc/matrix_transform.hpp>

#include <cmath>
#include <stdexcept>

namespace Engine {

    Camera::Camera(float fov, float nearPlane, float farPlane)
        : fov_(fov),
          nearPlane_(nearPlane),
          farPlane_(farPlane)
    {
        if (!std::isfinite(fov_) ||
            !std::isfinite(nearPlane_) ||
            !std::isfinite(farPlane_) ||
            fov_ <= 0.0f || fov_ >= 180.0f ||
            nearPlane_ <= 0.0f || farPlane_ <= nearPlane_) {
            throw std::invalid_argument("Invalid camera parameters");
        }
    }

    void Camera::setPosition(const glm::vec3& position) {
        position_ = position;
    }

    void Camera::setTarget(const glm::vec3& target) {
        target_ = target;
    }

    glm::mat4 Camera::getViewMatrix() const {
        return glm::lookAt(
            position_,
            target_,
            glm::vec3(0.0f, 1.0f, 0.0f)
        );
    }

    glm::mat4 Camera::getProjectionMatrix(float aspectRatio) const {
        if (!std::isfinite(aspectRatio) || aspectRatio <= 0.0f) {
            throw std::invalid_argument("Invalid camera aspect ratio");
        }

        return glm::perspective(
            glm::radians(fov_),
            aspectRatio,
            nearPlane_,
            farPlane_
        );
    }

}