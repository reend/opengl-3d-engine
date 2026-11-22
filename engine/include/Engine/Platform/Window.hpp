#pragma once 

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

    private:
        GLFWwindow* handle_ = nullptr;
    };

}