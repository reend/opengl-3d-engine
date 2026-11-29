#pragma once

#include <Engine/Platform/Window.hpp>
#include <Engine/Renderer/Renderer.hpp>
#include <Engine/Renderer/Shader.hpp>
#include <Engine/Renderer/Camera.hpp>
#include <Engine/Renderer/Mesh.hpp>
#include <Engine/Renderer/Texture.hpp>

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

        Camera camera_;
        Mesh floorMesh_;
        Texture floorTexture_;
    };

}