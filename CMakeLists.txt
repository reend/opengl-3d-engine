cmake_minimum_required(VERSION 3.20)

project(Knife
    VERSION 0.1.0
    LANGUAGES C CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_subdirectory(external/glad/cmake)
glad_add_library(glad_gl_core_33 STATIC API gl:core=3.3)

add_subdirectory(engine)
add_subdirectory(game)
