add_library(engine_core
  core/src/Application.cpp
  core/src/Log.cpp
  core/include/Application.hpp
  core/include/Log.hpp
)

add_subdirectory(platform)

target_include_directories(engine_core PUBLIC core/include)
target_compile_features(engine_core PUBLIC cxx_std_20)