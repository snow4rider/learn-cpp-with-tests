# Learn C++ with Tests

A hands-on, test-driven tour of modern C++ (C++23), CMake and GoogleTest, inspired by [Learn Go with Tests](https://quii.gitbook.io/learn-go-with-tests).

The point is to learn to **write meaningful tests**. In every chapter *you* write the test first, watch it fail, make it pass, and clean up. Each chapter is about thirty minutes, tells you the behaviour to build, and ends with a way to check that your tests are any good.

## What you need

- GCC 13+, Clang 17+ or MSVC 2022
- CMake 3.21+
- git (CMake uses it to download GoogleTest)

## Quick start

```sh
git clone <this repo> learn-cpp-with-tests && cd learn-cpp-with-tests
cmake --preset dev && cmake --build --preset dev && ctest --preset dev
```

You'll see chapter 00 build and pass, and the other chapters listed as *waiting for your test*. That's exactly right: nothing is written yet, and that's your job.

Start with [Part C](docs/c01-first-project.md), which builds up CMake from nothing to CTest, so the build stops being magic. Already comfortable with CMake? Skip straight to [chapter 00](docs/00-setup.md).

Want to see what finished looks like? Run `cmake --preset solutions && cmake --build --preset solutions && ctest --preset solutions`, which builds every finished chapter from `code/`.

## How each chapter works

1. **Read the "Your turn" box** at the top: it says what to build, and which files the build expects in `exercises/chNN_name/`. It does not show you test code.
2. **Write the test first.** Make it fail for the right reason (a missing file, a compile error, a wrong answer), and read the message.
3. **Make it pass** with the least code you can, then **refactor** while it stays green.
4. **Read on** to compare with the chapter's walkthrough. Your names and tests will differ from mine, and that's fine.
5. **Break it on purpose.** Near the end, each chapter lists ways to sabotage your own implementation. Every sabotage should turn a test red. One that doesn't is a hole in your tests.
6. **Peek at `code/chNN_name/`** last, if you're stuck or want to compare.

## Chapters

### Part C · CMake from scratch

Each is a small standalone project: the C++ is given, the `CMakeLists.txt` is your exercise.

| # | topic | you meet |
| --- | ----- | -------- |
| [C1](docs/c01-first-project.md) | First project | `project`, `add_executable`, configure vs build |
| [C2](docs/c02-libraries-and-targets.md) | Libraries and targets | `add_library`, `PUBLIC`/`PRIVATE`/`INTERFACE` |
| [C3](docs/c03-variables-and-options.md) | Variables and options | `set`, `option`, `-D`, build types, warnings |
| [C4](docs/c04-subdirectories-and-functions.md) | Subdirectories and functions | `add_subdirectory`, `function`, `cmake_parse_arguments` |
| [C5](docs/c05-ctest.md) | CTest | `enable_testing`, `add_test`, exit codes |
| [C6](docs/c06-fetchcontent-googletest.md) | FetchContent and GoogleTest | `FetchContent`, `gtest_discover_tests` |
| [C7](docs/c07-presets.md) | Presets | `CMakePresets.json` |
| [C8](docs/c08-this-books-build.md) | How this book is built | `add_chapter`, `file(GLOB)`, this repo's build |

### C++ with tests

| # | topic | you meet |
| --- | ----- | -------- |
| [00](docs/00-setup.md) | Setup | CMake, FetchContent, GoogleTest, presets |
| [01](docs/01-hello.md) | Hello, world | your first red bar, `TEST`, `EXPECT_EQ` |
| [02](docs/02-integers.md) | Integers | red/green/refactor, headers vs sources |
| [03](docs/03-iteration.md) | Iteration | `for`, `string_view`, `EXPECT_THROW` |
| [04](docs/04-vectors.md) | Vectors and span | `vector`, `span`, gMock matchers |
| [05](docs/05-shapes.md) | Shapes | `virtual`, `override`, `TEST_P` |
| [06](docs/06-wallet.md) | Wallet | `const`, references, `std::expected` |
| [07](docs/07-maps.md) | Maps | `unordered_map`, `optional`, structured bindings |
| [08](docs/08-dependency-injection.md) | Dependency injection | `std::ostream&`, `ostringstream` |
| [09](docs/09-mocking.md) | Mocking | gMock, test doubles, ordering |
| [10](docs/10-concurrency.md) | Concurrency | `std::async`, ThreadSanitizer |
| [11](docs/11-tooling.md) | Tooling | ASan, UBSan, TSan, clang-tidy, CI |

## Layout

```text
exercises/chNN_name/   YOUR work: starts as just a CMakeLists.txt
code/chNN_name/        the answer key: finished code and tests
exercises/cmake/cNN_*/ Part C: the C++ is given, you write the CMake
code/cmake/cNN_*/      Part C answer keys, each a standalone project
docs/                  the chapters
cmake/Chapter.cmake    add_chapter() helper
CMakePresets.json      dev, solutions, asan, tsan
```

Each exercise's `CMakeLists.txt` already names the files it expects (`add_chapter(...)`), so create those files in that folder. Until a chapter has a test file, the build skips it. Once it has a test but no source, CMake complains about the missing source file. That's your first red bar. Add files and just build again: the build notices new files by itself. You may also edit your exercise's `CMakeLists.txt` (to add a second source file, say).

## Useful commands

```sh
ctest --preset dev -R Repeat              # run tests matching a name
ctest --preset dev --output-on-failure    # show output of failing tests
cmake --preset solutions                  # the finished answer key
cmake --preset asan                       # answer key + AddressSanitizer + UBSan
cmake --preset tsan                       # answer key + ThreadSanitizer
cmake --preset dev -DLCT_CXX_STANDARD=20  # older standard (chapter 06 skips itself)
cmake --preset dev -DLCT_WARNINGS_AS_ERRORS=ON
```

Point the sanitizers at your own work too: `cmake --preset dev -DLCT_SANITIZE=ON` (or `-DLCT_TSAN=ON`). Run plain `cmake --preset dev` again to turn it off.

## An optional second drill

Once you've finished a chapter, try the reverse: delete your `.hpp`/`.cpp` but keep your tests, and rebuild the code from them. It's good practice at implementing against a spec, but it is not test-driven development, since the tests are already written.

## Verified on

GCC 13.3 and Clang 18.1 (Ubuntu 24.04), C++23 and C++20. Chapter 06 is skipped automatically where `std::expected` isn't available (Clang 18 with libstdc++ 13, or any C++20 build). **MSVC is untested.** GitHub Actions runs on every push: GCC 13 with the `dev`, `solutions`, `asan` and `tsan` presets, and Clang with `solutions`, plus every Part C project built and tested on its own, all passing.
