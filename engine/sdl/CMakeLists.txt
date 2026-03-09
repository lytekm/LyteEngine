include(FetchContent)

FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.2.0
)

FetchContent_MakeAvailable(SDL3)

add_library(engine_sdl INTERFACE)

target_include_directories(engine_sdl
    INTERFACE
        include
)

target_link_libraries(engine_sdl
    INTERFACE
        SDL3::SDL3
)
