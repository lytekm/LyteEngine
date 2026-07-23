add_library(engine_renderer INTERFACE)

target_include_directories(engine_renderer
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(engine_renderer
    INTERFACE
        glm
)

target_compile_features(engine_renderer INTERFACE cxx_std_20)
