#include <string_view>
#include <glm/mat4x4.hpp>
#include <span>

namespace Engine {

    class Shader {
    public:
        Shader(
            std::string_view vertexSource, 
            std::string_view fragmentSource
        );
        ~Shader();

        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;

        void bind() const;
        void setMat4(const char* name, const glm::mat4& matrix) const;

        void setInt(const char* name, int value) const;

        void setMat4Array(
            const char* name,
            std::span<const glm::mat4> matrices
        ) const;
    
    private:
        unsigned int program_ = 0;
    };

}