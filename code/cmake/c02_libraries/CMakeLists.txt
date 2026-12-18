cmake_minimum_required(VERSION 3.21)
project(hello LANGUAGES CXX)

add_library(greet STATIC src/greet.cpp)
# PUBLIC: greet needs this folder, and so does anything that links greet.
target_include_directories(greet PUBLIC include)

add_executable(hello main.cpp)
target_link_libraries(hello PRIVATE greet)
