#include <Engine/Core/Application.hpp>
#include <Engine/Core/File.hpp>

#include <array>
#include <iostream>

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
          camera_(60.0f, 0.1f, 200.0f),
          floorMesh_(floorVertices, floorIndices),
          floorTexture_(KNIFE_ASSETS_DIR "/textures/floor.png")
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
    }

    Application::~Application() {
        std::cout << "Application destroyed\n";
    }

    void Application::run() {
        std::cout << "Application running\n";

        while (!window_.shouldClose()) {
            window_.pollEvents();

            int width;
            int height;

            window_.getFramebufferSize(width, height);

            if (width <= 0 || height <= 0) {
                continue;
            }

            const float aspectRatio =
                static_cast<float>(width) /
                static_cast<float>(height);

            renderer_.beginFrame();

            worldShader_.bind();

            worldShader_.setMat4(
                "uModel",
                glm::mat4(1.0f)
            );

            worldShader_.setMat4(
                "uView",
                camera_.getViewMatrix()
            );

            worldShader_.setMat4(
                "uProjection",
                camera_.getProjectionMatrix(aspectRatio)
            );

            floorTexture_.bind(0);
            floorMesh_.draw();

            window_.swapBuffers();
        }
    }

}