#pragma once 

namespace Engine {

    class Renderer {
    public:
        Renderer();
        void beginFrame();
        void endFrame();
        void setViewport(int width, int height);
    };

}