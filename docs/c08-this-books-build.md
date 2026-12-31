# C8 · How this book is built

Your work: `exercises/cmake/c08_add_chapter/` · Answer key: `code/cmake/c08_add_chapter/`

The first half of this chapter writes a small `add_chapter` for a two-chapter mini book, with each chapter in its own folder under `chapters/`. The second half reads this book's real build files, line by line. Everything in them is something you've met in Part C.

## A small add_chapter

```cmake
# cmake/Chapter.cmake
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
```

C4's `hello_program` with C6's test setup inside. `CMAKE_CURRENT_SOURCE_DIR` is the folder of the `CMakeLists.txt` being processed: the chapter's, since that's where `add_chapter` is called from, not where the function was defined.

```cmake
# CMakeLists.txt (after the GoogleTest block from C6)
enable_testing()
include(GoogleTest)
include(cmake/Chapter.cmake)

file(GLOB chapter_dirs RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}/chapters ${CMAKE_CURRENT_SOURCE_DIR}/chapters/*)
list(SORT chapter_dirs)
foreach(dir IN LISTS chapter_dirs)
  add_subdirectory(chapters/${dir})
endforeach()
```

`file(GLOB …)` lists files matching a pattern at configure time; `RELATIVE` gives bare names (`c01_greet`) rather than full paths. The glob only runs when you configure, so after adding a chapter folder, configure again.

## Reading the real thing

Open each file beside this page.

### `CMakeLists.txt`

- `cmake_minimum_required`, `project`: C1.
- `set(LCT_CXX_STANDARD 17 CACHE STRING …)`: a cache variable (C3) with a description, made with `set(... CACHE ...)` instead of `option()` because it holds a value, not on/off. Then `set(CMAKE_CXX_STANDARD ${LCT_CXX_STANDARD})`.
- `option(LCT_WARNINGS_AS_ERRORS …)`, `option(LCT_SANITIZE …)`, `option(LCT_SOLUTIONS …)` and the rest: C3. `LCT` is the project's prefix.
- `if(LCT_SANITIZE) add_compile_options(...) add_link_options(...)`: the one place the book sets flags **globally**, on purpose. A sanitizer has to be in every object file, GoogleTest's included, or it reports nonsense.
- `FetchContent_Declare(googletest …)`: C6, word for word. `INSTALL_GTEST OFF` is another of GoogleTest's options, to skip its install rules.
- `add_subdirectory(code/ch00_setup)`: chapter 00 always builds.
- The `file(GLOB chapter_dirs …)` over `code/ch*`, then `if(LCT_SOLUTIONS)`: the same glob, plus a choice. Every chapter *name* comes from `code/`, and the option picks which tree to build: `code/` (the answer key) or `exercises/` (yours). `code/cmake/` doesn't match `ch*`, so Part C stays out of it.
- `set(LCT_EXERCISE ON)` before the exercise loop: a variable the subdirectories inherit (C4: variables flow down), so `add_chapter` knows which mode it's in.

### `cmake/Chapter.cmake`

The small `add_chapter`, plus three things:

- **Exercise mode.** When `LCT_EXERCISE` is on, it checks `if(EXISTS …)` for each test file. No test yet: `message(STATUS "…: waiting for your test …")` and `return()` from the function, so nothing is built. A test but a missing source: `message(FATAL_ERROR …)` with a friendlier message than CMake's own. That's the first red bar from chapter 01.
- **`file(GLOB _watch CONFIGURE_DEPENDS …)`.** The result is never used. `CONFIGURE_DEPENDS` makes the *build* step re-check the glob and reconfigure if the files changed. That's how "just build again: the build notices new files" works.
- **`gtest_discover_tests(… DISCOVERY_MODE PRE_TEST)`.** C6's discovery, but run when `ctest` starts instead of right after linking. Under a sanitizer, running the test program at build time is slow and can fail for reasons that have nothing to do with your tests.
- **`_lct_warnings(target)`.** C3's warning block as a function (C4). The leading underscore says "internal, don't call this from a chapter".
- `LIBS` and `TEST_LIBS` keywords let a chapter add libraries: chapters 04 and 09 link `GTest::gmock_main` through `TEST_LIBS`, and chapter 10 links `Threads::Threads` through `LIBS`.

### `CMakePresets.json`

C7. `dev` sets `LCT_SOLUTIONS` off; `solutions` inherits `dev` and turns it on; `asan` and `tsan` inherit `solutions` and turn on their sanitizer. Each has its own `binaryDir`, so all four builds sit side by side in `build/`.

### `exercises/ch02_integers/CMakeLists.txt`

```cmake
add_chapter(ch02_integers
  SOURCES integers.cpp
  TESTS integers_test.cpp)
```

One line per chapter, and now you know everything it does.

## Your turn

The folder is a two-chapter mini book: `chapters/c01_greet/` and `chapters/c02_add/`, each with its code, its GoogleTest tests, and a one-line `CMakeLists.txt` that calls `add_chapter(...)`. Nothing defines `add_chapter` yet. Write:

- `cmake/Chapter.cmake` with `add_chapter(<name> [SOURCES …] TESTS …)`: a static library from `SOURCES` (if any), a test executable `<name>_tests` linked to it and to GoogleTest, and every `TEST` registered with CTest;
- a top-level `CMakeLists.txt` that fetches GoogleTest and adds **every folder in `chapters/`**, so a third chapter needs no edit there.

**Check:** `ctest --test-dir build/c08` runs 4 tests. Copy `chapters/c02_add` to `chapters/c03_add_again` (rename it inside its `CMakeLists.txt`, too), configure again, and you have 6.

**You'll need:** everything from C1 to C7, plus `file(GLOB …)`.

## Break it on purpose

In your mini book:

- Move `include(GoogleTest)` below the chapter loop. What breaks, and why does the order matter for a function but not for target names (C4)?
- Print `${CMAKE_CURRENT_LIST_DIR}` with `message` twice: at the top of `cmake/Chapter.cmake`, and inside `add_chapter`. Why are they different folders? (A function runs where it's *called*.)
- Add a chapter folder and *build* without configuring. Then add `CONFIGURE_DEPENDS` to your glob and try again.

## What you learned

- A project's build is targets, a few options, and a function that stamps out the same targets per folder.
- `file(GLOB)` finds folders; `CONFIGURE_DEPENDS` keeps it fresh at build time.
- Nothing in this book's `CMakeLists.txt`, `cmake/Chapter.cmake` or `CMakePresets.json` is new to you.

## Exercises

1. Give your `add_chapter` exercise mode: skip a chapter whose test file doesn't exist yet, with a `STATUS` message.
2. Add a `TEST_LIBS` keyword that defaults to `GTest::gtest_main`, as the real one does.

Part C is done. Next: [00 · Setup](00-setup.md), where you build this book's own project.
