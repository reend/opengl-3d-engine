#include <Engine/Core/Application.hpp>
#include <iostream>

namespace Engine {

Application::Application() 
    : window_(1280, 720, "KnifeEngine")
{
    std::cout << "Application created\n";

    int width;
    int height;

    window_.getFramebufferSize(width, height);
    renderer_.setViewport(width, height);
    window_.setFramebufferResizeCallback(
        [this](int width, int height) 
        {
            renderer_.setViewport(width, height);
        }
    );
}

Application::~Application() {
    std::cout << "Application destroyed\n";
}

void Application::run() {
    std::cout << "Application running\n";

    while (!window_.shouldClose()) {
        window_.pollEvents();
        renderer_.beginFrame();
        window_.swapBuffers();
    }
}

}