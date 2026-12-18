add_library(greet STATIC src/greet.cpp)
target_include_directories(greet PUBLIC include)
hello_warnings(greet)
