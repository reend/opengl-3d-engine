#include <Engine/Core/Application.hpp>
#include <Engine/Core/File.hpp>

#include <array>
#include <iostream>
#include <chrono>
#include <algorithm>
#include <cmath>
#include <glm/trigonometric.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/geometric.hpp>

namespace Engine {

    namespace {

        constexpr std::array<Vertex, 4> floorVertices{{
            {-50.0f, 0.0f, -50.0f,  0.0f,  0.0f},
            {-50.0f, 0.0f,  50.0f,  0.0f, 50.0f},
            { 50.0f, 0.0f,  50.0f, 50.0f, 50.0f},
            { 50.0f, 0.0f, -50.0f, 50.0f,  0.0f}
        }};

        constexpr std::array<std::uint32_t, 6> floorIndices{
            0, 1, 2,
            0, 2, 3
        };

    }

    Application::Application()
        : window_(1280, 720, "Knife"),
          worldShader_(
              readTextFile(KNIFE_ASSETS_DIR "/shaders/world.vert"),
              readTextFile(KNIFE_ASSETS_DIR "/shaders/world.frag")
            ),
            skinnedShader_(
    readTextFile(KNIFE_ASSETS_DIR "/shaders/skinned.vert"),
                readTextFile(KNIFE_ASSETS_DIR "/shaders/world.frag")
            ),
          camera_(60.0f, 0.1f, 200.0f),
          floorMesh_(floorVertices, floorIndices),
          floorTexture_(KNIFE_ASSETS_DIR "/textures/floor.png"),
          character_(
        KNIFE_ASSETS_DIR "/models/mushroom/SKM_Mushroom.fbx"
            ),
          characterTexture_(
                KNIFE_ASSETS_DIR "/models/mushroom/textures/BaseColor.tga"
            ),
        idleAnimation_(
        KNIFE_ASSETS_DIR "/models/mushroom/animations/Idle.fbx"
            ),
            walkAnimation_(
                KNIFE_ASSETS_DIR "/models/mushroom/animations/Walk.fbx"
            )
    {
        std::cout << "Application created\n";

        int width;
        int height;

        window_.getFramebufferSize(width, height);
        renderer_.setViewport(width, height);

        window_.setFramebufferResizeCallback(
            [this](int width, int height) {
                renderer_.setViewport(width, height);
            }
        );

        camera_.setPosition(glm::vec3(0.0f, 3.0f, 6.0f));
        camera_.setTarget(glm::vec3(0.0f, 2.0f, 0.0f));

        worldShader_.bind();
        worldShader_.setInt("uTexture", 0);

        window_.setCursorCaptured(true);

        skinnedShader_.bind();
        skinnedShader_.setInt("uTexture", 0);

        character_.validateAnimation(idleAnimation_);
        character_.validateAnimation(walkAnimation_);
    }

    Application::~Application() {
        std::cout << "Application destroyed\n";
    }

    void Application::update(float deltaTime) {
        if (window_.isKeyPressed(Key::Escape)) {
            window_.requestClose();
        }

        double mouseX;
        double mouseY;

        window_.getCursorPosition(mouseX, mouseY);

        if (firstMouse_) {
            lastMouseX_ = mouseX;
            lastMouseY_ = mouseY;
            firstMouse_ = false;
        }

        const float offsetX =
            static_cast<float>(mouseX - lastMouseX_);

        const float offsetY =
            static_cast<float>(lastMouseY_ - mouseY);

        lastMouseX_ = mouseX;
        lastMouseY_ = mouseY;

        constexpr float sensitivity = 0.1f;

        cameraYaw_ -= offsetX * sensitivity;
        cameraPitch_ += offsetY * sensitivity;

        cameraYaw_ = std::remainder(cameraYaw_, 360.0f);
        cameraPitch_ = std::clamp(cameraPitch_, -10.0f, 80.0f);

        updateCharacter(deltaTime);
        updateCamera();
        updateAnimation(deltaTime);
    }

    void Application::run() {
        std::cout << "Application running\n";

        using Clock = std::chrono::steady_clock;

        auto lastTime = Clock::now();

        while (!window_.shouldClose()) {
            window_.pollEvents();

            const auto currentTime = Clock::now();

            const float deltaTime = std::min(
                std::chrono::duration<float>(
                    currentTime - lastTime
                ).count(),
                0.1f
            );

            lastTime = currentTime;

            int width;
            int height;

            window_.getFramebufferSize(width, height);

            if (width <= 0 || height <= 0) {
                firstMouse_ = true;
                continue;
            }

            update(deltaTime);

            const float aspectRatio =
                static_cast<float>(width) /
                static_cast<float>(height);

            renderer_.beginFrame();

            worldShader_.bind();

            worldShader_.setMat4("uModel", glm::mat4(1.0f));
            worldShader_.setMat4("uView", camera_.getViewMatrix());
            worldShader_.setMat4(
                "uProjection",
                camera_.getProjectionMatrix(aspectRatio)
            );

            floorTexture_.bind(0);
            floorMesh_.draw();

            const glm::mat4 characterTransform =
            glm::translate(
                glm::mat4(1.0f),
                characterPosition_
            ) *
            glm::rotate(
                glm::mat4(1.0f),
                glm::radians(characterYaw_),
                glm::vec3(0.0f, 1.0f, 0.0f)
            ) *
            glm::scale(
                glm::mat4(1.0f),
                glm::vec3(0.01f)
            );

            skinnedShader_.bind();

            skinnedShader_.setMat4(
                "uView",
                camera_.getViewMatrix()
            );

            skinnedShader_.setMat4(
                "uProjection",
                camera_.getProjectionMatrix(aspectRatio)
            );

            characterTexture_.bind(0);

            character_.drawAnimated(
                skinnedShader_,
                characterTransform,
                idleAnimation_,
                walkAnimation_,
                idleTime_,
                walkTime_,
                animationBlend_
            );

            window_.swapBuffers();
        }
    }

    void Application::updateCharacter(float deltaTime) {
        constexpr float moveSpeed = 2.0f;
        constexpr float turnSpeed = 720.0f;

        const float yaw = glm::radians(cameraYaw_);

        const glm::vec3 forward(
            -std::sin(yaw),
            0.0f,
            -std::cos(yaw)
        );

        const glm::vec3 right(
            std::cos(yaw),
            0.0f,
            -std::sin(yaw)
        );

        glm::vec3 direction(0.0f);

        if (window_.isKeyPressed(Key::W)) {
            direction += forward;
        }

        if (window_.isKeyPressed(Key::S)) {
            direction -= forward;
        }

        if (window_.isKeyPressed(Key::D)) {
            direction += right;
        }

        if (window_.isKeyPressed(Key::A)) {
            direction -= right;
        }

        characterMoving_ =
            glm::dot(direction, direction) > 0.0f;

        if (!characterMoving_) {
            return;
        }

        direction = glm::normalize(direction);

        characterPosition_ +=
            direction * moveSpeed * deltaTime;

        const float targetYaw = glm::degrees(
            std::atan2(direction.x, direction.z)
        );

        const float difference = std::remainder(
            targetYaw - characterYaw_,
            360.0f
        );

        const float maxTurn = turnSpeed * deltaTime;

        characterYaw_ += std::clamp(
            difference,
            -maxTurn,
            maxTurn
        );

        characterYaw_ = std::remainder(
            characterYaw_,
            360.0f
        );
    }

    void Application::updateCamera() {
        constexpr float distance = 3.5f;
        constexpr float targetHeight = 0.8f;

        const float yaw = glm::radians(cameraYaw_);
        const float pitch = glm::radians(cameraPitch_);

        const glm::vec3 target =
            characterPosition_ +
            glm::vec3(0.0f, targetHeight, 0.0f);

        const glm::vec3 offset(
            distance * std::cos(pitch) * std::sin(yaw),
            distance * std::sin(pitch),
            distance * std::cos(pitch) * std::cos(yaw)
        );

        camera_.setPosition(target + offset);
        camera_.setTarget(target);
    }

    void Application::updateAnimation(float deltaTime) {
        constexpr float transitionDuration = 0.2f;

        idleTime_ = std::fmod(
            idleTime_ +
            deltaTime * idleAnimation_.getTicksPerSecond(),
            idleAnimation_.getDuration()
        );

        if (characterMoving_ || animationBlend_ > 0.0f) {
            walkTime_ = std::fmod(
                walkTime_ +
                deltaTime * walkAnimation_.getTicksPerSecond(),
                walkAnimation_.getDuration()
            );
        }

        const float blendStep =
            deltaTime / transitionDuration;

        if (characterMoving_) {
            animationBlend_ = std::min(
                animationBlend_ + blendStep,
                1.0f
            );
        } else {
            animationBlend_ = std::max(
                animationBlend_ - blendStep,
                0.0f
            );
        }

        if (animationBlend_ == 0.0f) {
            walkTime_ = 0.0f;
        }
    }
}