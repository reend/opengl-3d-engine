#pragma once
#include <Engine/Platform/Window.hpp>
#include <Engine/Renderer/Renderer.hpp>
#include <Engine/Renderer/Shader.hpp>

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
    };
}