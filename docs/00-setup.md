# 00 · Setup: CMake and GoogleTest

In Go you type `go test` and it just works. C++ has no test runner, no package manager, and no opinion on how to build things. So before we write a single test, we spend ten minutes running the book's own build.

If you did [Part C](c01-first-project.md), every file here will look familiar. If you skipped it, you need the tools listed in [C1](c01-first-project.md#what-you-need) (a C++ compiler, CMake 3.21+ and git), and you can treat the build as given for now: [C8](c08-this-books-build.md) explains it line by line.

## The shape of the repo

```text
CMakeLists.txt          top level: standard, GoogleTest, finds every chapter
cmake/Chapter.cmake     add_chapter(): one line per chapter
CMakePresets.json       "dev", "solutions", "asan" and "tsan" presets
code/chNN_name/        the answer key: every finished chapter
exercises/chNN_name/   YOUR work: starts as just a CMakeLists.txt
code/cmake/, exercises/cmake/   Part C: standalone CMake projects, not part of this build
docs/                   what you're reading
```

Each chapter has a folder in `code/` (the answer key) and one in `exercises/` (yours), and calls one helper:

```cmake
add_chapter(ch01_hello
  SOURCES hello.cpp
  TESTS hello_test.cpp)
```

That builds a library from `SOURCES`, a test executable from `TESTS`, links GoogleTest, and registers every `TEST(...)` with CTest so `ctest` can list and run them individually. You write a cut-down version of it yourself in [C8](c08-this-books-build.md).

## Build and run everything

```sh
cmake --preset dev            # configure (first run downloads GoogleTest)
cmake --build --preset dev    # compile
ctest --preset dev            # run all tests
```

The `dev` preset builds chapter 00 and **your** work from `exercises/`. Chapter 00 is one ready-made test, `Setup.ToolchainWorks` (`code/ch00_setup/setup_test.cpp`): you don't edit it, it only proves your compiler, CMake and GoogleTest work, so a fresh clone has something green. Chapters 01 to 10 will say `waiting for your test` until you create their test files, which is correct. To see everything finished, use `cmake --preset solutions` instead (the same three steps with `--preset solutions`). When you add files to an exercise, just build again: the build notices them.

Run one chapter's tests:

```sh
ctest --preset dev -R Setup
```

Or run its executable directly for nicer output:

```sh
./build/dev/code/ch00_setup/ch00_setup_tests
```

## How to use this book

Read the chapter first: it walks through one solution, test by test. Near the end, **Your turn** says what to build and which file names the build expects in `exercises/chNN_name/`. Write the test first, watch it fail, make it pass, refactor. Then **Break it on purpose** shows you how to check your tests can actually fail. The finished code in `code/` is the answer key: peek last.

A test is *meaningful* when it would catch a real bug. Keep these in mind from chapter 01 on:

- **The name says the behaviour.** `NegativeCountThrows`, not `Test2`.
- **One behaviour per test.** If the name needs "and", split it.
- **Cover the edges and the errors.** Zero, one, many, empty, and the input that makes no sense.
- **After a failure, check the state.** Not only that it failed, but that nothing else broke.
- **Make it fail first, and for the right reason.** Then sabotage the finished code to prove the test can still fail.

## Presets, warnings and sanitizers

`CMakePresets.json` gives you named configurations ([C7](c07-presets.md) explains the format):

| preset      | what it does                                                                                           |
| ----------- | ------------------------------------------------------------------------------------------------------ |
| `dev`       | Debug build with `-Wall -Wextra -Wpedantic`; builds chapter 00 and your `exercises/`                   |
| `solutions` | Same, but builds the finished answer key for every chapter                                             |
| `asan`      | Same, plus AddressSanitizer and UBSan: catches memory bugs while tests run, and stops on the first one |
| `tsan`      | Same, plus ThreadSanitizer: catches data races (chapter 10)                                            |

The sanitizer presets are for GCC and Clang. MSVC is untested here.

Try the `asan` preset now; it costs nothing:

```sh
cmake --preset asan && cmake --build --preset asan && ctest --preset asan
```

Want warnings to be errors? `cmake --preset dev -DLCT_WARNINGS_AS_ERRORS=ON`.

The book is written in C++17. Want to build with a newer standard? `-DLCT_CXX_STANDARD=20`. The value sticks in the build folder until you pass another one.

## What you learned

- C++ needs a build system (CMake) and a test framework (GoogleTest) and nothing ships by default.
- `FetchContent` downloads GoogleTest at configure time. No installing it system-wide.
- `ctest` runs every discovered test; `-R name` filters.
- Presets name your configurations; the sanitizer presets catch bugs while tests run.

## Exercises

1. Run `ctest --preset dev --verbose` and find where GoogleTest's own output appears.
2. Break the CMake on purpose (misspell `setup_test.cpp` in `code/ch00_setup/CMakeLists.txt`) and read the error. Get comfortable with what CMake complaints look like. Then fix it back.

Next: [01 · Hello, world](01-hello.md), your first red bar.
