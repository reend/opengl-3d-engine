#pragma once

#include <string>

namespace Engine {

    class Texture {
    public:
        explicit Texture(const std::string& path);
        ~Texture();

        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;

        void bind(unsigned int unit = 0) const;

    private:
        unsigned int id_ = 0;
    };

}