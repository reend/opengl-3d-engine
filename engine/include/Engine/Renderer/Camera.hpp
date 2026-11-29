#pragma once

#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>

namespace Engine {

    class Camera {
    public:
        Camera(float fov, float nearPlane, float farPlane);

        void setPosition(const glm::vec3& position);
        void setTarget(const glm::vec3& target);

        [[nodiscard]] glm::mat4 getViewMatrix() const;
        [[nodiscard]] glm::mat4 getProjectionMatrix(float aspectRatio) const;

    private:
        glm::vec3 position_{0.0f, 3.0f, 6.0f};
        glm::vec3 target_{0.0f, 0.0f, 0.0f};

        float fov_;
        float nearPlane_;
        float farPlane_;
    };

}