#pragma once

#include <Engine/Platform/Window.hpp>
#include <Engine/Renderer/Renderer.hpp>
#include <Engine/Renderer/Shader.hpp>
#include <Engine/Renderer/Camera.hpp>
#include <Engine/Renderer/Mesh.hpp>
#include <Engine/Renderer/Texture.hpp>
#include <Engine/Renderer/Model.hpp>
#include <Engine/Renderer/Animation.hpp>

namespace Engine {

    class Application {
    public:
        Application();
        ~Application();

        void run();

    private:
        Window window_;
        Renderer renderer_;
        Shader worldShader_;
        Shader skinnedShader_;

        Camera camera_;
        Mesh floorMesh_;
        Texture floorTexture_;

        Model character_;
        Texture characterTexture_;
        Animation idleAnimation_;
        Animation walkAnimation_;

        float idleTime_ = 0.0f;
        float walkTime_ = 0.0f;
        float animationBlend_ = 0.0f;

        void updateAnimation(float deltaTime);

        void update(float deltaTime);

        float cameraYaw_ = 0.0f;
        float cameraPitch_ = 15.0f;

        double lastMouseX_ = 0.0;
        double lastMouseY_ = 0.0;

        bool firstMouse_ = true;

        glm::vec3 characterPosition_{0.0f};
        float characterYaw_ = 0.0f;
        bool characterMoving_ = false;

        void updateCharacter(float deltaTime);

        void updateCamera();
    };

}