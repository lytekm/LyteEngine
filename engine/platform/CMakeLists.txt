add_library(engine_platform
    src/Window.cpp
    src/Time.cpp
    src/Inputs.cpp
)

target_include_directories(engine_platform
    PUBLIC
        include
)

target_link_libraries(engine_platform
    PUBLIC
        engine_sdl
)
