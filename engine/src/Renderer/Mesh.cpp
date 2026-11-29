#include <Engine/Renderer/Mesh.hpp>

#include <glad/gl.h>

#include <algorithm>
#include <cstddef>
#include <limits>
#include <stdexcept>

namespace Engine {

    Mesh::Mesh(std::span<const Vertex> vertices,
               std::span<const std::uint32_t> indices)
    {
        if (vertices.empty() || indices.empty()) {
            throw std::invalid_argument("Mesh geometry cannot be empty");
        }

        if (indices.size() % 3 != 0) {
            throw std::invalid_argument("Invalid triangle index count");
        }

        if (indices.size() > std::numeric_limits<GLsizei>::max()) {
            throw std::invalid_argument("Too many mesh indices");
        }

        if (std::ranges::any_of(indices, [&](std::uint32_t index) {
            return index >= vertices.size();
        })) {
            throw std::invalid_argument("Mesh index out of bounds");
        }

        indexCount_ = static_cast<GLsizei>(indices.size());

        glGenVertexArrays(1, &vao_);
        glGenBuffers(1, &vbo_);
        glGenBuffers(1, &ebo_);

        if (vao_ == 0 || vbo_ == 0 || ebo_ == 0) {
            glDeleteVertexArrays(1, &vao_);
            glDeleteBuffers(1, &vbo_);
            glDeleteBuffers(1, &ebo_);

            throw std::runtime_error("Failed to create mesh resources");
        }

        glBindVertexArray(vao_);

        glBindBuffer(GL_ARRAY_BUFFER, vbo_);
        glBufferData(
            GL_ARRAY_BUFFER,
            static_cast<GLsizeiptr>(vertices.size_bytes()),
            vertices.data(),
            GL_STATIC_DRAW
        );

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo_);
        glBufferData(
            GL_ELEMENT_ARRAY_BUFFER,
            static_cast<GLsizeiptr>(indices.size_bytes()),
            indices.data(),
            GL_STATIC_DRAW
        );

        glVertexAttribPointer(
            0, 3, GL_FLOAT, GL_FALSE,
            sizeof(Vertex),
            reinterpret_cast<const void*>(offsetof(Vertex, x))
        );
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(
            1, 2, GL_FLOAT, GL_FALSE,
            sizeof(Vertex),
            reinterpret_cast<const void*>(offsetof(Vertex, u))
        );
        glEnableVertexAttribArray(1);

        glVertexAttribIPointer(
            2,
            4,
            GL_INT,
            sizeof(Vertex),
            reinterpret_cast<const void*>(offsetof(Vertex, boneIds))
        );

        glEnableVertexAttribArray(2);

        glVertexAttribPointer(
            3,
            4,
            GL_FLOAT,
            GL_FALSE,
            sizeof(Vertex),
            reinterpret_cast<const void*>(offsetof(Vertex, boneWeights))
        );

        glEnableVertexAttribArray(3);

        glBindVertexArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);
    }

    Mesh::~Mesh()
    {
        glDeleteVertexArrays(1, &vao_);
        glDeleteBuffers(1, &vbo_);
        glDeleteBuffers(1, &ebo_);
    }

    void Mesh::draw() const
    {
        glBindVertexArray(vao_);

        glDrawElements(
            GL_TRIANGLES,
            indexCount_,
            GL_UNSIGNED_INT,
            nullptr
        );

        glBindVertexArray(0);
    }

}