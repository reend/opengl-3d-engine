add_library(KnifeEngine STATIC
    src/Core/Application.cpp
)

target_include_directories(KnifeEngine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(KnifeEngine
    PUBLIC cxx_std_20
)
    