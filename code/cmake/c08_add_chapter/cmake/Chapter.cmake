# add_chapter(<name> [SOURCES a.cpp ...] TESTS t.cpp ...)
#
# Builds <name> (a static library, if SOURCES are given) and <name>_tests
# (a GoogleTest executable), and registers every TEST() with CTest.
function(add_chapter name)
  cmake_parse_arguments(ARG "" "" "SOURCES;TESTS" ${ARGN})
  if(NOT ARG_TESTS)
    message(FATAL_ERROR "add_chapter(${name}): give at least one file in TESTS")
  endif()

  set(deps "")
  if(ARG_SOURCES)
    add_library(${name} STATIC ${ARG_SOURCES})
    target_include_directories(${name} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
    set(deps ${name})
  endif()

  add_executable(${name}_tests ${ARG_TESTS})
  target_link_libraries(${name}_tests PRIVATE ${deps} GTest::gtest_main)
  gtest_discover_tests(${name}_tests)
endfunction()
