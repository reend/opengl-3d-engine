#include <Engine/Core/File.hpp>

#include <fstream>
#include <iterator>
#include <stdexcept>
#include <string>

namespace Engine {

std::string readTextFile(std::string_view path)
{
    std::ifstream file(std::string{path}, std::ios::binary);

    if (!file)
    {
        throw std::runtime_error(
            "Failed to open file: " + std::string{path}
        );
    }

    std::string content{
        std::istreambuf_iterator<char>{file},
        std::istreambuf_iterator<char>{}
    };

    if (file.bad())
    {
        throw std::runtime_error(
            "Failed to read file: " + std::string{path}
        );
    }

    return content;
}

} // namespace Engine