cmake_minimum_required(VERSION 3.21)
project(hello LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.17.0
  GIT_SHALLOW    TRUE
)
# Windows: use the same C runtime as our code. Harmless elsewhere.
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_library(greet STATIC src/greet.cpp)
target_include_directories(greet PUBLIC include)

enable_testing()
include(GoogleTest)

add_executable(greet_tests greet_test.cpp)
target_link_libraries(greet_tests PRIVATE greet GTest::gtest_main)
gtest_discover_tests(greet_tests)
