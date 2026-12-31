cmake_minimum_required(VERSION 3.21)
project(mini_book LANGUAGES CXX)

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
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()
include(GoogleTest)
include(cmake/Chapter.cmake)

# Every folder in chapters/ is a chapter. Add one and re-run cmake: no edit here.
file(GLOB chapter_dirs RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}/chapters ${CMAKE_CURRENT_SOURCE_DIR}/chapters/*)
list(SORT chapter_dirs)
foreach(dir IN LISTS chapter_dirs)
  add_subdirectory(chapters/${dir})
endforeach()
