#include <Engine/Platform/Window.hpp>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <stdexcept>

namespace Engine {

    Window::Window(int width, int height, const char* title) {
        if (glfwInit() != GLFW_TRUE) {
            throw std::runtime_error("Failed to initialize GLFW");
        }

        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
        glfwWindowHint(
        GLFW_OPENGL_PROFILE,
        GLFW_OPENGL_CORE_PROFILE
        );

        handle_ = glfwCreateWindow(
            width,
            height,
            title,
            nullptr,
            nullptr
        );

        if (!handle_) {
            glfwTerminate();
            throw std::runtime_error("Failed to create GLFW window");
        }

        glfwMakeContextCurrent(handle_);

        if (!gladLoadGL(glfwGetProcAddress))
        {
            glfwDestroyWindow(handle_);
            glfwTerminate();
            throw std::runtime_error("Failed to initialize GLAD");
        }
    }

    Window::~Window() {
        if (handle_) {
            glfwDestroyWindow(handle_);
        }
        glfwTerminate();
    }

    void Window::getFramebufferSize(int& width, int& height) const {
        glfwGetFramebufferSize(handle_, &width, &height);
    }

    void Window::pollEvents() {
        glfwPollEvents();
    }

    void Window::swapBuffers() {
        glfwSwapBuffers(handle_);
    }

    bool Window::shouldClose() const {
        return glfwWindowShouldClose(handle_);
    }

    void Window::requestClose() {
        glfwSetWindowShouldClose(handle_, GLFW_TRUE);
    }

}