# C4 · Subdirectories and functions

Your work: `exercises/cmake/c04_subdirectories/` · Answer key: `code/cmake/c04_subdirectories/`

One `CMakeLists.txt` for a whole project gets long. Real projects give each folder its own, and wrap repeated steps in functions. This is exactly how this book is built: one `add_chapter(...)` line per chapter.

Here the code is split into `greet/` (the library) and `app/` (the program).

## add_subdirectory

```cmake
# CMakeLists.txt (top level)
cmake_minimum_required(VERSION 3.21)
project(hello LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(cmake/Helpers.cmake)

add_subdirectory(greet)
add_subdirectory(app)
```

`add_subdirectory(greet)` runs `greet/CMakeLists.txt`. Inside it, relative paths are relative to `greet/`:

```cmake
# greet/CMakeLists.txt
add_library(greet STATIC src/greet.cpp)
target_include_directories(greet PUBLIC include)
hello_warnings(greet)
```

Its build output goes to a matching folder, so the program ends up in `build/c04/app/hello`.

**Targets are global; variables are not.** `app/` can link `greet` even though it was defined in another folder. But a variable you `set` inside `greet/CMakeLists.txt` is gone when you come back up: each subdirectory gets a *copy* of its parent's variables. That's why the standard is set at the top, before the `add_subdirectory` calls.

## include

`include(cmake/Helpers.cmake)` pastes in another file of CMake code, in the *same* scope. Use it for shared helpers. By convention, those files end in `.cmake` and live in a `cmake/` folder.

## Functions

```cmake
function(hello_warnings target)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4)
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
  endif()
endfunction()
```

Arguments are named in the first line. A function has its own variable scope, so nothing it sets leaks out; the targets it changes are global, so its effects do.

## Keyword arguments

We want one call per program: `hello_program(hello SOURCES main.cpp LIBS greet)`. It can look like a built-in command, because `cmake_parse_arguments` splits the arguments into groups:

```cmake
function(hello_program name)
  cmake_parse_arguments(ARG "" "" "SOURCES;LIBS" ${ARGN})
  if(NOT ARG_SOURCES)
    message(FATAL_ERROR "hello_program(${name}): give at least one file in SOURCES")
  endif()
  add_executable(${name} ${ARG_SOURCES})
  target_link_libraries(${name} PRIVATE ${ARG_LIBS})
  hello_warnings(${name})
endfunction()
```

- `${ARGN}` is every argument after the named ones.
- The three lists given to `cmake_parse_arguments` are: flags (`FOO` alone), single values (`FOO x`), and multi-value keywords (`FOO x y z`). Here, two multi-value ones.
- Each one becomes a variable with the prefix: `ARG_SOURCES`, `ARG_LIBS`.

Now `app/CMakeLists.txt` is just:

```cmake
hello_program(hello
  SOURCES main.cpp
  LIBS greet)
```

Compare with this book's own `exercises/ch02_integers/CMakeLists.txt`. Same shape.

## Your turn

The folder holds `greet/` and `app/`, with the C++ but no CMake. Write:

- a top-level `CMakeLists.txt` that pulls in both folders;
- a `CMakeLists.txt` in each folder for its own target;
- `cmake/Helpers.cmake` with a function `hello_program(<name> SOURCES … LIBS …)` that makes an executable with warnings on and links `LIBS`, and that stops configure with a clear message if `SOURCES` is missing.

**Check:** it builds, `./build/c04/app/hello` prints `Hello, world`, and `app/CMakeLists.txt` is a single `hello_program(...)` call.

**You'll need:** `add_subdirectory`, `include`, `function`, `cmake_parse_arguments`.

## Break it on purpose

- Swap the two `add_subdirectory` lines so `app` comes first. Does it still work? (Targets can be linked before they're defined; CMake resolves names at the end.)
- Move the `include(cmake/Helpers.cmake)` line below the `add_subdirectory` calls. What error, and why?
- Call `hello_program(oops LIBS greet)` with no `SOURCES`. You should get your own message, not CMake's:

  ```text
  CMake Error at cmake/Helpers.cmake:7 (message):
    hello_program(oops): give at least one file in SOURCES
  ```

## What you learned

- `add_subdirectory` for one `CMakeLists.txt` per folder; targets are global, variables flow down only.
- `include` for shared `.cmake` files; `function` plus `cmake_parse_arguments` for your own commands.
- Validate a function's arguments and fail at configure time with `FATAL_ERROR`.

## Exercises

1. Add an option flag to `hello_program`: `hello_program(hello NO_WARNINGS SOURCES …)`. (Hint: the first list of `cmake_parse_arguments`.)
2. Set a variable inside `greet/CMakeLists.txt` and `message()` it from the top level after `add_subdirectory(greet)`. Then try `set(... PARENT_SCOPE)`.

Next: [C5 · CTest](c05-ctest.md).
