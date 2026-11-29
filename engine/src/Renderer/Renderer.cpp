#include <Engine/Renderer/Renderer.hpp>
#include <glad/gl.h>

namespace Engine {

    Renderer::Renderer() {
        glEnable(GL_DEPTH_TEST);

        glClearColor(0.45f, 0.65f, 0.85f, 1.0f);
    }

    void Renderer::beginFrame() {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void Renderer::setViewport(int width, int height) {
        glViewport(0, 0, width, height);
    }

}