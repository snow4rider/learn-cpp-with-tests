# add_chapter(<name> [SOURCES a.cpp ...] TESTS t.cpp ... [LIBS ...] [TEST_LIBS ...])
#
# Builds <name> (static lib, if SOURCES given) and <name>_tests (gtest exe),
# and registers every TEST() with CTest.
function(add_chapter name)
  cmake_parse_arguments(ARG "" "" "SOURCES;TESTS;LIBS;TEST_LIBS" ${ARGN})

  set(_deps "")
  if(ARG_SOURCES)
    add_library(${name} STATIC ${ARG_SOURCES})
    target_include_directories(${name} PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
    if(ARG_LIBS)
      target_link_libraries(${name} PUBLIC ${ARG_LIBS})
    endif()
    _lct_warnings(${name})
    set(_deps ${name})
  endif()

  if(NOT ARG_TEST_LIBS)
    set(ARG_TEST_LIBS GTest::gtest_main)
  endif()

  add_executable(${name}_tests ${ARG_TESTS})
  target_link_libraries(${name}_tests PRIVATE ${_deps} ${ARG_TEST_LIBS})
  _lct_warnings(${name}_tests)

  # PRE_TEST: discover tests when ctest runs, not at build time (plays nice with sanitizers).
  gtest_discover_tests(${name}_tests DISCOVERY_MODE PRE_TEST)
endfunction()

function(_lct_warnings target)
  if(LCT_CLANG_TIDY)
    set_target_properties(${target} PROPERTIES CXX_CLANG_TIDY "clang-tidy")
  endif()
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4)
    if(LCT_WARNINGS_AS_ERRORS)
      target_compile_options(${target} PRIVATE /WX)
    endif()
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    if(LCT_WARNINGS_AS_ERRORS)
      target_compile_options(${target} PRIVATE -Werror)
    endif()
  endif()
endfunction()
