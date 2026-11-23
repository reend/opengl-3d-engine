#include <string_view>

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
    
    private:
        unsigned int program_ = 0;
    };

}