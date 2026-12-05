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

```text
CMakeLists.txt          top level: standard, GoogleTest, finds every chapter
cmake/Chapter.cmake     add_chapter(): one line per chapter
CMakePresets.json       "dev", "solutions", "asan" and "tsan" presets
code/chNN_name/        the answer key: every finished chapter
exercises/chNN_name/   YOUR work: starts as just a CMakeLists.txt
docs/                   what you're reading
```

Each chapter has a folder in `code/` (the answer key) and one in `exercises/` (yours), and calls one helper:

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

The `dev` preset builds chapter 00 and **your** work from `exercises/`. Chapters 01 to 09 will say `waiting for your test` until you create their test files, which is correct. To see everything finished, use `cmake --preset solutions` instead (the same three steps with `--preset solutions`). Chapter 00 is the only chapter you edit inside `code/`: it is a worked example, so a fresh clone has something green. When you add files to an exercise, just build again: the build notices them.

Run one chapter's tests:

```sh
ctest --preset dev -R Hello
```

Or run its executable directly for nicer output:

```sh
./build/dev/code/ch00_setup/ch00_setup_tests
```

## How to use this book

Every chapter starts with a **Your turn** box. It says what to build and which file names the build expects in `exercises/chNN_name/`. Write the test first, watch it fail, make it pass, refactor, then read the chapter to compare. Near the end, **Break it on purpose** shows you how to check your tests can actually fail. The finished code in `code/` is the answer key: peek last.

A test is *meaningful* when it would catch a real bug. Keep these in mind from chapter 01 on:

- **The name says the behaviour.** `NegativeCountThrows`, not `Test2`.
- **One behaviour per test.** If the name needs "and", split it.
- **Cover the edges and the errors.** Zero, one, many, empty, and the input that makes no sense.
- **After a failure, check the state.** Not only that it failed, but that nothing else broke.
- **Make it fail first, and for the right reason.** Then sabotage the finished code to prove the test can still fail.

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

```text
CMake Error at cmake/Chapter.cmake (add_library):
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

```text
[ RUN      ] Hello.SaysHelloWorld
[       OK ] Hello.SaysHelloWorld (0 ms)
[  PASSED  ] 1 test.
```

Green.

## Seeing a real failure

Change the return string to `"Hello, wurld"` and run again. GoogleTest tells you exactly what went wrong:

```text
Failure
Expected equality of these values:
  hello()
    Which is: "Hello, wurld"
  "Hello, world"
```

Fix it back. You just did red, green, and a pointless refactor (nothing to clean up yet).

## Presets, warnings and sanitizers

`CMakePresets.json` gives you named configurations:

| preset      | what it does                                                                                           |
| ----------- | ------------------------------------------------------------------------------------------------------ |
| `dev`       | Debug build with `-Wall -Wextra -Wpedantic`; builds chapter 00 and your `exercises/`                   |
| `solutions` | Same, but builds the finished answer key for every chapter                                             |
| `asan`      | Same, plus AddressSanitizer and UBSan: catches memory bugs while tests run, and stops on the first one |
| `tsan`      | Same, plus ThreadSanitizer: catches data races (chapter 09)                                            |

The sanitizer presets are for GCC and Clang. MSVC is untested here.

Try the `asan` preset now; it costs nothing:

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
