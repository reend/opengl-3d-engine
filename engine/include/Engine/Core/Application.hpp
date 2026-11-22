#pragma once
#include <Engine/Platform/Window.hpp>
#include <Engine/Renderer/Renderer.hpp>

namespace Engine {
    class Application {
    public: 
        Application();
        ~Application();
        void run();

    private:
        Window window_;
        Renderer renderer_;
    };
}