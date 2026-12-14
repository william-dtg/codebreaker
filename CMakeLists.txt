cmake_minimum_required(VERSION 3.23)

project(codebreaker)

add_executable(hello)

target_sources(hello
  PRIVATE
    src/hello.cpp
)
