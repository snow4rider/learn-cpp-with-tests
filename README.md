# Learn C++ with Tests

A hands-on, test-driven tour of modern C++ (C++23), CMake and GoogleTest, inspired by [Learn Go with Tests](https://quii.gitbook.io/learn-go-with-tests).

Every chapter follows the same loop: **write a test, watch it fail, make it pass, clean up.** Each one is about thirty minutes, ends with exercises, and has working code you can build and run.

## What you need

- GCC 13+, Clang 17+ or MSVC 2022
- CMake 3.21+
- git (CMake uses it to download GoogleTest)

## Quick start

```sh
git clone <this repo> learn-cpp-with-tests && cd learn-cpp-with-tests
cmake --preset dev
cmake --build --preset dev
ctest --preset dev
```

All green? Great, now read [chapter 00](docs/00-setup.md).

## Chapters

| # | topic | you meet |
|---|-------|----------|
| [00](docs/00-setup.md) | Setup | CMake, FetchContent, GoogleTest, presets |
| [01](docs/01-integers.md) | Integers | red/green/refactor, headers vs sources |
| [02](docs/02-iteration.md) | Iteration | `for`, `string_view`, `EXPECT_THROW` |
| [03](docs/03-vectors.md) | Vectors and span | `vector`, `span`, gMock matchers |
| [04](docs/04-shapes.md) | Shapes | `virtual`, `override`, `TEST_P` |
| [05](docs/05-wallet.md) | Wallet | `const`, references, `std::expected` |
| [06](docs/06-maps.md) | Maps | `unordered_map`, `optional`, structured bindings |
| [07](docs/07-dependency-injection.md) | Dependency injection | `std::ostream&`, `ostringstream` |
| [08](docs/08-mocking.md) | Mocking | gMock, test doubles, ordering |
| [09](docs/09-concurrency.md) | Concurrency | `std::async`, ThreadSanitizer |
| [10](docs/10-tooling.md) | Tooling | ASan, UBSan, TSan, clang-tidy, CI |

## Layout

```
code/chNN_name/   the finished code and tests for each chapter
docs/             the chapters
cmake/Chapter.cmake   add_chapter() helper
CMakePresets.json     dev, asan, tsan
```

The `code/` directories hold the *finished* solutions. For the real experience, delete a chapter's implementation (keep the tests!) and rebuild it yourself, red to green.

## Useful commands

```sh
ctest --preset dev -R Repeat              # run tests matching a name
ctest --preset dev --output-on-failure    # show output of failing tests
cmake --preset asan                       # AddressSanitizer + UBSan
cmake --preset tsan                       # ThreadSanitizer
cmake --preset dev -DLCT_CXX_STANDARD=20  # older standard (chapter 05 skips itself)
cmake --preset dev -DLCT_WARNINGS_AS_ERRORS=ON
```

## Verified on

GCC 13.3 and Clang 18.1 (Ubuntu 24.04), C++23 and C++20. Chapter 05 is skipped automatically where `std::expected` isn't available (Clang 18 with libstdc++ 13, or any C++20 build). **MSVC is untested.**
