# 00 · Setup: CMake, GoogleTest, and your first red bar

In Go you type `go test` and it just works. C++ has no test runner, no package manager, and no opinion on how to build things. So before we write a single test, we spend ten minutes wiring up the machinery. After this chapter you never touch it again.

You will need:

- A C++ compiler: **GCC 13+**, **Clang 17+** or **MSVC 2022**
- **CMake 3.21+**
- **git** (CMake uses it to fetch GoogleTest)

Check:

```sh
cmake --version
g++ --version   # or clang++
```

## The shape of the repo

```
CMakeLists.txt          top level: standard, GoogleTest, finds every chapter
cmake/Chapter.cmake     add_chapter(): one line per chapter
CMakePresets.json       "dev", "asan" and "tsan" presets
code/ch00_setup/        this chapter's code
docs/                   what you're reading
```

Each chapter lives in `code/chNN_name/` and calls one helper:

```cmake
add_chapter(ch00_setup
  SOURCES hello.cpp
  TESTS hello_test.cpp)
```

That builds a library from `SOURCES`, a test executable from `TESTS`, links GoogleTest, and registers every `TEST(...)` with CTest so `ctest` can list and run them individually.

## Build and run everything

```sh
cmake --preset dev            # configure (first run downloads GoogleTest)
cmake --build --preset dev    # compile
ctest --preset dev            # run all tests
```

Run one chapter's tests:

```sh
ctest --preset dev -R Hello
```

Or run its executable directly for nicer output:

```sh
./build/dev/code/ch00_setup/ch00_setup_tests
```

## Your first red bar

The rule of this book: **the test comes first, and you watch it fail.** A test you never saw fail might not test anything.

Here's the test (`code/ch00_setup/hello_test.cpp`):

```cpp
#include "hello.hpp"

#include <gtest/gtest.h>

TEST(Hello, SaysHelloWorld) {
  EXPECT_EQ(hello(), "Hello, world");
}
```

`TEST(Suite, Name)` declares a test. `EXPECT_EQ(actual, expected)` checks equality and, if it fails, prints both values.

Try to build it with `hello.hpp` and `hello.cpp` missing. CMake refuses:

```
CMake Error at cmake/Chapter.cmake:10 (add_library):
  Cannot find source file: hello.cpp
```

Red. That's the compiler asking you to write the thing.

## Green

Make the smallest thing that compiles and passes.

`hello.hpp` is the **interface**, which other files include:

```cpp
#pragma once

#include <string>

std::string hello();
```

`hello.cpp` is the **implementation**, compiled once:

```cpp
#include "hello.hpp"

std::string hello() {
  return "Hello, world";
}
```

Build and run:

```
[ RUN      ] Hello.SaysHelloWorld
[       OK ] Hello.SaysHelloWorld (0 ms)
[  PASSED  ] 1 test.
```

Green.

## Seeing a real failure

Change the return string to `"Hello, wurld"` and run again. GoogleTest tells you exactly what went wrong:

```
Failure
Expected equality of these values:
  hello()
    Which is: "Hello, wurld"
  "Hello, world"
```

Fix it back. You just did red, green, and a pointless refactor (nothing to clean up yet).

## Presets, warnings and sanitizers

`CMakePresets.json` gives you named configurations:

| preset | what it does |
|--------|--------------|
| `dev`  | Debug build with `-Wall -Wextra -Wpedantic` |
| `asan` | Same, plus AddressSanitizer and UBSan: catches memory bugs while tests run, and stops on the first one |
| `tsan` | Same, plus ThreadSanitizer: catches data races (chapter 09) |

The sanitizer presets are for GCC and Clang. MSVC is untested here.

Try the second one now; it costs nothing:

```sh
cmake --preset asan && cmake --build --preset asan && ctest --preset asan
```

Want warnings to be errors? `cmake --preset dev -DLCT_WARNINGS_AS_ERRORS=ON`.

Want C++20 instead of 23? `-DLCT_CXX_STANDARD=20`. Only chapter 05 needs 23 and it skips itself cleanly otherwise.

## What you learned

- C++ needs a build system (CMake) and a test framework (GoogleTest) and nothing ships by default.
- `FetchContent` downloads GoogleTest at configure time. No installing it system-wide.
- A **header** declares, a **source file** defines.
- `ctest` runs every discovered test; `-R name` filters.
- Red first. Always.

## Exercises

1. Add a second test, `TEST(Hello, GreetsAPerson)`, for `hello("Chris")` returning `"Hello, Chris"`. What happens to your first test? (Hint: overloads.)
2. Run `ctest --preset dev --verbose` and find where GoogleTest's own output appears.
3. Break the CMake on purpose (misspell `hello.cpp`) and read the error. Get comfortable with what CMake complaints look like.
