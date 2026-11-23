#pragma once

#include <string>
#include <string_view>

namespace Engine {

    [[nodiscard]] std::string readTextFile(std::string_view path);

}