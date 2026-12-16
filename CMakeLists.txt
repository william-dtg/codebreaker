cmake_minimum_required(VERSION 3.23)

project(codebreaker)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(hello)

target_sources(hello
  PRIVATE
    src/hello.cpp
)

add_executable(codebreaker)

target_sources(codebreaker
  PRIVATE
    src/main.cpp
    src/Code.cpp
)

target_include_directories(codebreaker PRIVATE include)
