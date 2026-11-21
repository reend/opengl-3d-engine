#include <Engine/Core/Application.hpp>
#include <iostream>

namespace Engine {

Application::Application() {
    std::cout << "Application created\n";
}

Application::~Application() {
    std::cout << "Application destroyed\n";
}

void Application::run() {
    std::cout << "Application running\n";
}

}