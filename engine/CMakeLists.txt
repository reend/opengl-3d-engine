
find_package(glfw3 3.3 REQUIRED)
find_package(glm CONFIG REQUIRED)
find_package(assimp CONFIG REQUIRED)

add_library(KnifeEngine STATIC
    src/Core/Application.cpp
    src/Core/File.cpp
    src/Platform/Window.cpp
    src/Renderer/Renderer.cpp
    src/Renderer/Shader.cpp
    src/Renderer/Mesh.cpp
    src/Renderer/Camera.cpp
    src/Renderer/Texture.cpp
    src/Renderer/Model.cpp
    src/Renderer/Animation.cpp
)

target_include_directories(KnifeEngine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_include_directories(KnifeEngine PRIVATE
    ${PROJECT_SOURCE_DIR}/external/stb
)

target_link_libraries(KnifeEngine
    PUBLIC
        glm::glm
    PRIVATE
        glfw
        glad_gl_core_33
        assimp::assimp
)

target_compile_features(KnifeEngine
    PUBLIC cxx_std_20
)

target_compile_definitions(KnifeEngine PRIVATE
    KNIFE_ASSETS_DIR="${PROJECT_SOURCE_DIR}/assets"
)
    