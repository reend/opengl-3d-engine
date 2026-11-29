#include <Engine/Renderer/Texture.hpp>

#include <glad/gl.h>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

#include <memory>
#include <stdexcept>

namespace Engine {

    Texture::Texture(const std::string& path) {
        stbi_set_flip_vertically_on_load(1);

        int width = 0;
        int height = 0;
        int channels = 0;

        std::unique_ptr<stbi_uc, decltype(&stbi_image_free)> pixels(
            stbi_load(
                path.c_str(),
                &width,
                &height,
                &channels,
                STBI_rgb_alpha
            ),
            stbi_image_free
        );

        if (!pixels) {
            throw std::runtime_error(
                "Failed to load texture: " + path
            );
        }

        glGenTextures(1, &id_);

        if (id_ == 0) {
            throw std::runtime_error("Failed to create texture");
        }

        glBindTexture(GL_TEXTURE_2D, id_);

        glTexParameteri(
            GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT
        );

        glTexParameteri(
            GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT
        );

        glTexParameteri(
            GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
            GL_LINEAR_MIPMAP_LINEAR
        );

        glTexParameteri(
            GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR
        );

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RGBA8,
            width,
            height,
            0,
            GL_RGBA,
            GL_UNSIGNED_BYTE,
            pixels.get()
        );

        glGenerateMipmap(GL_TEXTURE_2D);

        glBindTexture(GL_TEXTURE_2D, 0);
    }

    Texture::~Texture() {
        glDeleteTextures(1, &id_);
    }

    void Texture::bind(unsigned int unit) const {
        glActiveTexture(GL_TEXTURE0 + unit);
        glBindTexture(GL_TEXTURE_2D, id_);
    }

}