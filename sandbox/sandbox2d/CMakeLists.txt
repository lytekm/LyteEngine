add_executable(sandbox2d
    main.cpp
)

target_link_libraries(sandbox2d
    PRIVATE
        engine_core
        engine_opengl
)
