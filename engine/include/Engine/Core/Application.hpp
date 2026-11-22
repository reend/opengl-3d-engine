#pragma once
#include <Engine/Platform/Window.hpp>

namespace Engine {
    class Application {
    public: 
        Application();
        ~Application();
        void run();

    private:
        Window window_;
    };
}