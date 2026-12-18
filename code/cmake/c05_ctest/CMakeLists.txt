cmake_minimum_required(VERSION 3.21)
project(hello LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(greet STATIC src/greet.cpp)
target_include_directories(greet PUBLIC include)

enable_testing()

add_executable(greet_test greet_test.cpp)
target_link_libraries(greet_test PRIVATE greet)

add_test(NAME GreetsTheWorld COMMAND greet_test world "Hello, world")
add_test(NAME GreetsChris COMMAND greet_test Chris "Hello, Chris")
