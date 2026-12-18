cmake_minimum_required(VERSION 3.23)

project(codebreaker)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")
set(CMAKE_C_FLAGS_RELEASE "-O3 -DNDEBUG")

set(CMAKE_C_FLAGS_PROFILE "-O2 -g -pg")
set(CMAKE_EXE_LINKER_FLAGS_PROFILE "-pg")

include(FetchContent)

FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.18.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(CodeTests
  tests/CodeSpaceNarrowingTests.cpp
  tests/CodeGenerationTests.cpp
  tests/CodePinTests.cpp
  tests/PinMappingTests.cpp
  src/Code.cpp
  src/Guess.cpp
  src/GuessResult.cpp
)

target_include_directories(CodeTests PRIVATE include)

target_link_libraries(CodeTests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(CodeTests)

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
  src/Guess.cpp
  src/GuessResult.cpp
)

target_include_directories(codebreaker PRIVATE include)
