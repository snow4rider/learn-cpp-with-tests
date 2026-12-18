# C2 · Libraries and targets

Your work: `exercises/cmake/c02_libraries/` · Answer key: `code/cmake/c02_libraries/`

> **Your turn.** The folder holds `include/greet.hpp`, `src/greet.cpp` and `main.cpp`. Write the `CMakeLists.txt`.
>
> **Behaviour:** `greet` is built as its own **library**, and the program `hello` links it and prints `Hello, world`.
>
> **Check:**
>
> ```sh
> cmake -S exercises/cmake/c02_libraries -B build/c02
> cmake --build build/c02
> ./build/c02/hello
> ```
>
> **Think about:** `main.cpp` says `#include "greet.hpp"`, but the header lives in `include/`. Who tells the compiler where to look, and should `hello` have to repeat it?
>
> **You'll need:** `add_library`, `target_include_directories`, `target_link_libraries`.

Every chapter of this book splits its code the same way: a library with the real code, and a separate program (the tests) that uses it. This chapter is that split, by hand.

## The layout

```text
include/greet.hpp   the interface: what greet() looks like
src/greet.cpp       the implementation
main.cpp            the program that uses it
```

## Green

```cmake
cmake_minimum_required(VERSION 3.21)
project(hello LANGUAGES CXX)

add_library(greet STATIC src/greet.cpp)
target_include_directories(greet PUBLIC include)

add_executable(hello main.cpp)
target_link_libraries(hello PRIVATE greet)
```

- `add_library(greet STATIC src/greet.cpp)` is a second target. `STATIC` means an archive (`libgreet.a`, `greet.lib`) that gets copied into whatever links it.
- `target_include_directories(greet PUBLIC include)` adds `include/` to the header search path.
- `target_link_libraries(hello PRIVATE greet)` says `hello` uses `greet`.

## Targets carry their requirements

The keyword in the middle is the important part of this chapter. Each setting you put on a target has a **scope**:

| keyword     | used to build this target | passed on to targets that link it |
| ----------- | ------------------------- | --------------------------------- |
| `PRIVATE`   | yes                       | no                                |
| `PUBLIC`    | yes                       | yes                               |
| `INTERFACE` | no                        | yes                               |

`greet.cpp` needs `include/` to find its own header, and so does anyone who calls `greet()`. So the include folder is `PUBLIC`. Because of that, `hello` gets `include/` **just by linking `greet`**: you never wrote an include path for `hello`.

This is the idea that makes CMake scale: a target says what it needs and what its users need, once, and linking passes it along. Old CMake code sets global variables (`include_directories(...)`, `CMAKE_CXX_FLAGS`) instead. Avoid those: everything in this book is set per target.

The second keyword, on `target_link_libraries(hello PRIVATE greet)`, works the same way: `hello` is a program nobody links, so `PRIVATE`. A library that uses `greet` in its own header would say `PUBLIC`.

## Break it on purpose

Each one, then undo it:

- Change `PUBLIC include` to `PRIVATE include`. The library still builds; `hello` doesn't:

  ```text
  main.cpp:1:10: fatal error: 'greet.hpp' file not found
  ```

- Delete the `target_link_libraries` line. You might expect a linker error about `greet`. You get the **same header error**, because the include path only reaches `hello` through the link. Requirements travel along links.
- Misspell the library: `target_link_libraries(hello PRIVATE gret)`. CMake doesn't stop you: a name that isn't a target is taken as a library file on disk (`-lgret`). What error do you get, and at which step?

## What you learned

- `add_library` makes a library target; `target_link_libraries` connects targets.
- `PRIVATE`, `PUBLIC` and `INTERFACE` say who else gets a setting.
- Set things **on targets**, not globally.

## Exercises

1. Turn `greet` into a header-only library: move the function body into the header (mark it `inline`), delete `src/greet.cpp`, and use `add_library(greet INTERFACE)`. Which keyword must `target_include_directories` use now?
2. Change `STATIC` to `SHARED` and rebuild. What new file appears in `build/c02`?

Next: [C3 · Variables, options and warnings](c03-variables-and-options.md).
