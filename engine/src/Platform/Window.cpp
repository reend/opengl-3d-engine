#include <Engine/Platform/Window.hpp>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <stdexcept>
#include <utility>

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

        glfwSetWindowUserPointer(handle_, this);

        glfwSetFramebufferSizeCallback(
            handle_,
            [](GLFWwindow* handle, int width, int height)
            {
                auto* window = static_cast<Window*>(glfwGetWindowUserPointer(handle));
                if (window->framebufferResizeCallback_) {
                    window->framebufferResizeCallback_(width, height);
                }
            } 
        );
    }

    Window::~Window() {
        if (handle_) {
            glfwDestroyWindow(handle_);
        }
        glfwTerminate();
    }

    bool Window::isKeyPressed(Key key) const {
        int code;

        switch (key) {
            case Key::W: code = GLFW_KEY_W; break;
            case Key::A: code = GLFW_KEY_A; break;
            case Key::S: code = GLFW_KEY_S; break;
            case Key::D: code = GLFW_KEY_D; break;
            case Key::Space: code = GLFW_KEY_SPACE; break;
            case Key::LeftShift: code = GLFW_KEY_LEFT_SHIFT; break;
            case Key::Escape: code = GLFW_KEY_ESCAPE; break;
            default: return false;
        }

        return glfwGetKey(handle_, code) == GLFW_PRESS;
    }

    void Window::getCursorPosition(double& x, double& y) const {
        glfwGetCursorPos(handle_, &x, &y);
    }

    void Window::setCursorCaptured(bool captured) {
        glfwSetInputMode(
            handle_,
            GLFW_CURSOR,
            captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL
        );
    }

    void Window::setFramebufferResizeCallback(FramebufferResizeCallback callback) {
        framebufferResizeCallback_ = std::move(callback);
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