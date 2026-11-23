
find_package(glfw3 3.3 REQUIRED)

add_library(KnifeEngine STATIC
    src/Core/Application.cpp
    src/Core/File.cpp
    src/Platform/Window.cpp
    src/Renderer/Renderer.cpp
    src/Renderer/Shader.cpp
)

target_include_directories(KnifeEngine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(KnifeEngine
    PRIVATE 
        glfw
        glad_gl_core_33
)

target_compile_features(KnifeEngine
    PUBLIC cxx_std_20
)

target_compile_definitions(KnifeEngine PRIVATE
    KNIFE_ASSETS_DIR="${PROJECT_SOURCE_DIR}/assets"
)
    