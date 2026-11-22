#include <Engine/Renderer/Renderer.hpp>
#include <glad/gl.h>

namespace Engine {

    Renderer::Renderer() {
        glEnable(GL_DEPTH_TEST);
    }

    void Renderer::beginFrame() {
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    }

    void Renderer::endFrame() {

    }

    void Renderer::setViewport(int width, int height) {
        glViewport(0, 0, width, height);
    }

}