cmake_minimum_required(VERSION 3.23)

project(codebreaker)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(CodePinTests
  tests/CodePinTests.cpp
  src/Code.cpp
)

target_include_directories(CodePinTests PRIVATE include)

target_link_libraries(CodePinTests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(CodePinTests)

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
