#include <Engine/Core/Application.hpp>
#include <iostream>

namespace Engine {

Application::Application() 
    : window_(1280, 720, "KnifeEngine")
{
    std::cout << "Application created\n";
}

Application::~Application() {
    std::cout << "Application destroyed\n";
}

void Application::run() {
    std::cout << "Application running\n";

    while (!window_.shouldClose()) {
        window_.pollEvents();
        window_.swapBuffers();
    }
}

}