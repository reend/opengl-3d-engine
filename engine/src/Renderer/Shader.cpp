#include <Engine/Renderer/Shader.hpp>

#include <glad/gl.h>
#include <stdexcept>
#include <string>
#include <string_view>
#include <glm/gtc/type_ptr.hpp>

namespace {

    GLuint compileShader(GLenum type, std::string_view source) {
        const GLuint shader = glCreateShader(type);

        const char* sourceData = source.data();
        const GLint sourceLength = static_cast<GLint>(source.size());

        glShaderSource(shader, 1, &sourceData, &sourceLength);
        glCompileShader(shader);

        GLint success = GL_FALSE;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

        if (success != GL_TRUE) {
            GLint logLength = 0;
            glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &logLength);

            std::string log(static_cast<std::size_t>(logLength), '\0');

            GLsizei written = 0;
            glGetShaderInfoLog(shader, logLength, &written, log.data());

            log.resize(static_cast<std::size_t>(written));

            glDeleteShader(shader);

            throw std::runtime_error("Shader compilation failed:\n" + log);
        }

        return shader;
    }

}

namespace Engine {

    Shader::Shader(std::string_view vertexSource, std::string_view fragmentSource) {

        if (vertexSource.empty() || fragmentSource.empty())
        {
            throw std::invalid_argument("Shader source cannot be empty");
        }

        const GLuint vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
        GLuint fragmentShader = 0;

        try {
            fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);
        } catch (...) {
            glDeleteShader(vertexShader);
            throw;
        }

        program_ = glCreateProgram();

        if (program_ == 0)
        {
            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);

            throw std::runtime_error("Failed to create shader program");
        }

        glAttachShader(program_, vertexShader);
        glAttachShader(program_, fragmentShader);

        glLinkProgram(program_);
        GLint success = GL_FALSE;
        glGetProgramiv(program_, GL_LINK_STATUS, &success);

        if (success != GL_TRUE) {
            GLint logLength = 0;
            glGetProgramiv(program_, GL_INFO_LOG_LENGTH, &logLength);

            std::string log(static_cast<std::size_t>(logLength), '\0');

            GLsizei written = 0;
            glGetProgramInfoLog(program_, logLength, &written, log.data());

            log.resize(static_cast<std::size_t>(written));

            glDeleteShader(vertexShader);
            glDeleteShader(fragmentShader);
            glDeleteProgram(program_);
            program_ = 0;

            throw std::runtime_error("Shader linking failed:\n" + log);
        }

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
    }

    Shader::~Shader() {
        if (program_ != 0) {
            glDeleteProgram(program_);
        }
    }

    void Shader::bind() const {
        glUseProgram(program_);
    }

    void Shader::setMat4(const char* name, const glm::mat4& matrix) const {
        const GLint location = glGetUniformLocation(program_, name);

        glUniformMatrix4fv(
            location,
            1,
            GL_FALSE,
            glm::value_ptr(matrix)
        );
    }

    void Shader::setInt(const char* name, int value) const {
        const GLint location = glGetUniformLocation(program_, name);

        glUniform1i(location, value);
    }

    void Shader::setMat4Array(
    const char* name,
    std::span<const glm::mat4> matrices
    ) const {
        if (matrices.empty()) {
            return;
        }

        const GLint location =
            glGetUniformLocation(program_, name);

        glUniformMatrix4fv(
            location,
            static_cast<GLsizei>(matrices.size()),
            GL_FALSE,
            glm::value_ptr(matrices.front())
        );
    }

}