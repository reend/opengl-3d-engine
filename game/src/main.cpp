#include <Engine/Core/Application.hpp>
#include <exception>
#include <iostream>

int main() {
    try {
    Engine::Application app;
    app.run();
    } catch (const std::exception& e) {
        std::cerr << "Unhandled exception: " << e.what() << '\n';
        return 1;
    } catch (...) {
        std::cerr << "Unknown exception\n";
    }

    return 0;
}
