# C3 · Variables, options and warnings

Your work: `exercises/cmake/c03_options/` · Answer key: `code/cmake/c03_options/`

> **Your turn.** Same files as C2. Write a `CMakeLists.txt` that builds `greet` and `hello` as before, and also:
>
> - uses C++17, and refuses to build if the compiler can't do it;
> - turns on warnings for both targets (`-Wall -Wextra -Wpedantic`, or `/W4` on MSVC);
> - has an option `HELLO_WARNINGS_AS_ERRORS`, off by default, that makes warnings errors;
> - prints the build type while configuring, and defaults to `Debug`.
>
> **Check:** `cmake -S exercises/cmake/c03_options -B build/c03 -DHELLO_WARNINGS_AS_ERRORS=ON` shows `-- Build type: Debug`, and the build is clean. Add an unused variable to `greet.cpp`: the build should now fail.
>
> **You'll need:** `set`, `option`, `if`, `message`, `target_compile_options`.

This is the chapter where CMake starts to look like a language.

## Variables

```cmake
set(CMAKE_CXX_STANDARD 17)
message(STATUS "Standard: ${CMAKE_CXX_STANDARD}")
```

`set(NAME value)` stores a string; `${NAME}` reads it. Everything in CMake is a string, and a list is a string with semicolons (`a;b;c`). Variables named `CMAKE_*` are CMake's own: setting them changes how CMake behaves.

## The C++ standard

```cmake
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
```

The first line asks for C++17. Without the second, CMake quietly falls back to an older standard if the compiler lacks C++17; with it, configure fails instead. The third asks for plain `-std=c++17`, not GNU's `-std=gnu++17` dialect. Set these before `add_library`/`add_executable`: targets read them when they're created.

## Options and the cache

```cmake
option(HELLO_WARNINGS_AS_ERRORS "Treat warnings as errors" OFF)
```

An `option` is an on/off variable the person **building** chooses:

```sh
cmake -S … -B build/c03 -DHELLO_WARNINGS_AS_ERRORS=ON
```

`-D` values go into `CMakeCache.txt` in the build folder, and they **stick**: the next configure of that folder still has it `ON` until you say `-DHELLO_WARNINGS_AS_ERRORS=OFF` (or delete the build folder). Run `cmake -L -N build/c03` to list the cached options.

Prefix your options with the project's name. Options are global, and a dependency you pull in later (C6) has its own.

## Build types

`CMAKE_BUILD_TYPE` picks optimisation and debug info: `Debug` (no optimisation, full debug info), `Release` (optimised), `RelWithDebInfo`, `MinSizeRel`. It's empty unless someone sets it, which means *no* flags at all, so default it:

```cmake
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
```

`message(STATUS …)` prints `-- Build type: Debug` while configuring. `message(WARNING …)` and `message(FATAL_ERROR …)` are louder; `FATAL_ERROR` stops configure.

(Visual Studio and Xcode generators build several types from one folder and ignore this variable; you choose with `cmake --build … --config Release` instead.)

## Warnings, per target

```cmake
foreach(target IN ITEMS greet hello)
  if(MSVC)
    target_compile_options(${target} PRIVATE /W4)
    if(HELLO_WARNINGS_AS_ERRORS)
      target_compile_options(${target} PRIVATE /WX)
    endif()
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
    if(HELLO_WARNINGS_AS_ERRORS)
      target_compile_options(${target} PRIVATE -Werror)
    endif()
  endif()
endforeach()
```

`if(MSVC)` is true when the compiler is Microsoft's. The flags are `PRIVATE`: they are how *we* build, and nobody linking `greet` should inherit our warning policy.

Writing the same block for every target is already getting tiresome. The next chapter turns it into a function.

## Break it on purpose

- Configure once with `-DHELLO_WARNINGS_AS_ERRORS=ON`, then again with no `-D` at all. Is it still on? Where is that remembered?
- Set `CMAKE_CXX_STANDARD` *after* `add_library`. Does `greet` still get the `-std=c++17` flag? (Look at the compile command: `cmake --build build/c03 --verbose`.)
- Make the warning flags `PUBLIC`. What changes for `hello`?

## What you learned

- `set` and `${}` for variables; `option` and `-D` for choices made at configure time.
- Cache variables persist in the build folder.
- `CMAKE_CXX_STANDARD`, `CMAKE_BUILD_TYPE`, and `target_compile_options` for per-target flags.

## Exercises

1. Add an option `HELLO_SHOUT` that, when on, defines a macro with `target_compile_definitions(greet PRIVATE HELLO_SHOUT)`; make `greet()` return upper case when it's defined.
2. Run `cmake --build build/c03 --verbose` and find the `-Wall` and `-std=c++17` flags in the compile command.

Next: [C4 · Subdirectories and functions](c04-subdirectories-and-functions.md).
