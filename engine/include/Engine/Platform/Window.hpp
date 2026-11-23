#pragma once 
#include <functional>

struct GLFWwindow;

namespace Engine {

    class Window {
    public:
        Window(int width, int height, const char* title);
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        void pollEvents();
        void swapBuffers();

        [[nodiscard]] bool shouldClose() const;
        void requestClose();

        void getFramebufferSize(int& width, int& height) const;

        using FramebufferResizeCallback = std::function<void(int, int)>;
        void setFramebufferResizeCallback(FramebufferResizeCallback callback);

    private:
        GLFWwindow* handle_ = nullptr;
        FramebufferResizeCallback framebufferResizeCallback_ {};
    };

}