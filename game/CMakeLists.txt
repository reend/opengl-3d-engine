add_executable(KnifeGame
    src/main.cpp
)

target_link_libraries(KnifeGame
    PRIVATE KnifeEngine
)