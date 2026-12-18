cmake_minimum_required(VERSION 3.21)
project(learn_cpp_with_tests LANGUAGES CXX)

set(LCT_CXX_STANDARD 23 CACHE STRING "C++ standard (20 works for everything except chapter 06)")
option(LCT_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)
option(LCT_SANITIZE "Build with AddressSanitizer + UBSan" OFF)
option(LCT_CLANG_TIDY "Run clang-tidy on chapter code while building" OFF)
option(LCT_SOLUTIONS "Build the finished answer key (code/) instead of your exercises/" OFF)
option(LCT_TSAN "Build with ThreadSanitizer (cannot combine with LCT_SANITIZE)" OFF)

set(CMAKE_CXX_STANDARD ${LCT_CXX_STANDARD})
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(LCT_SANITIZE)
  add_compile_options(-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
  add_link_options(-fsanitize=address,undefined -fno-sanitize-recover=all)
endif()

if(LCT_SANITIZE AND LCT_TSAN)
  message(FATAL_ERROR "LCT_SANITIZE and LCT_TSAN cannot be combined")
endif()
if(LCT_TSAN)
  add_compile_options(-fsanitize=thread -fno-omit-frame-pointer)
  add_link_options(-fsanitize=thread)
endif()

include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.17.0
  GIT_SHALLOW    TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

include(GoogleTest)
include(cmake/Chapter.cmake)
enable_testing()

# Chapter 00 (setup) is a ready-made smoke test that always builds, so a fresh clone has something green.
add_subdirectory(code/ch00_setup)

file(GLOB chapter_dirs RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}/code ${CMAKE_CURRENT_SOURCE_DIR}/code/ch*)
list(SORT chapter_dirs)
list(REMOVE_ITEM chapter_dirs ch00_setup)

if(LCT_SOLUTIONS)
  # Answer key: every finished chapter.
  foreach(dir IN LISTS chapter_dirs)
    add_subdirectory(code/${dir})
  endforeach()
else()
  # Your work: exercises/chNN_name/ holds only a CMakeLists.txt until you add files.
  set(LCT_EXERCISE ON)
  foreach(dir IN LISTS chapter_dirs)
    add_subdirectory(exercises/${dir})
  endforeach()
  set(LCT_EXERCISE OFF)
endif()
