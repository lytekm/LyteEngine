find_package(OpenGL REQUIRED)

add_library(engine_opengl
    src/GLContext.cpp
    src/GLRenderer.cpp
)

target_include_directories(engine_opengl
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(engine_opengl PUBLIC cxx_std_20)

target_link_libraries(engine_opengl
    PUBLIC
        engine_renderer
        engine_platform
    PRIVATE
        engine_sdl
        OpenGL::GL
        thirdparty_glad
)
