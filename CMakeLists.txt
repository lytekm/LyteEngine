cmake_minimum_required(VERSION 3.25)
project(MyEngine VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(MYENGINE_BUILD_EDITOR "Build editor app" ON)
option(MYENGINE_BUILD_SANDBOX "Build sandbox apps" ON)
option(MYENGINE_BUILD_TESTS "Build tests" ON)

add_subdirectory(external)

add_subdirectory(engine)

if(MYENGINE_BUILD_EDITOR)
  add_subdirectory(editor)
endif()

if(MYENGINE_BUILD_SANDBOX)
  add_subdirectory(sandbox)
endif()

if(MYENGINE_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
