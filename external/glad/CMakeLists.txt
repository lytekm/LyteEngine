add_library(thirdparty_glad
    src/glad.c
)

target_include_directories(thirdparty_glad
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)
