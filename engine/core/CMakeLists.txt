add_library(engine_core
    src/Application.cpp
    src/Log.cpp
)

target_link_libraries(engine_core
    PUBLIC
        engine_platform
        engine_renderer
)

target_include_directories(engine_core PUBLIC include)
target_compile_features(engine_core PUBLIC cxx_std_20)
