#pragma once

#include <cstdint>
#include <span>
#include <array>

namespace Engine {

    struct Vertex {
        float x;
        float y;
        float z;

        float u;
        float v;

        std::array<std::int32_t, 4> boneIds{};
        std::array<float, 4> boneWeights{};
    };

    class Mesh {
    public:
        Mesh(std::span<const Vertex> vertices,
            std::span<const std::uint32_t> indices);

        ~Mesh();

        Mesh(const Mesh&) = delete;
        Mesh& operator=(const Mesh&) = delete;

        void draw() const;

    private:
        unsigned int vao_ = 0;
        unsigned int vbo_ = 0;
        unsigned int ebo_ = 0;

        int indexCount_ = 0;
    };

}