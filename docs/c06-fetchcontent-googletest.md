# C6 · FetchContent and GoogleTest

Your work: `exercises/cmake/c06_googletest/` · Answer key: `code/cmake/c06_googletest/`

> **Your turn.** Same `greet` library as C5. Replace the hand-rolled test with GoogleTest:
>
> - `greet_test.cpp` with two `TEST(...)`s: `"world"` and `"Chris"`;
> - a `CMakeLists.txt` that downloads GoogleTest at configure time, builds the tests, and makes **each `TEST` show up in `ctest` separately**.
>
> **Check:** `ctest --test-dir build/c06` lists `Greet.GreetsTheWorld` and `Greet.GreetsChris`.
>
> **You'll need:** `FetchContent_Declare`, `FetchContent_MakeAvailable`, `GTest::gtest_main`, `include(GoogleTest)`, `gtest_discover_tests`. git must be installed.

C5's test program worked, but you wrote the comparison, the message and the exit code yourself. A framework does that for every test, and prints both values when one fails. C++ has no package manager, so the question is how to get one.

## FetchContent

```cmake
include(FetchContent)
FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest.git
  GIT_TAG        v1.17.0
  GIT_SHALLOW    TRUE
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)
```

- `include(FetchContent)` loads a module that ships with CMake.
- `FetchContent_Declare` says where the code is. **Pin a tag**: `v1.17.0`, not a branch, so the build you get next year is the build you got today. `GIT_SHALLOW` skips the history.
- `FetchContent_MakeAvailable` clones it into `build/c06/_deps/` during configure, then `add_subdirectory`s it, exactly as if it were one of your folders. Its targets (`GTest::gtest`, `GTest::gtest_main`, `GTest::gmock`) are now yours to link.
- `gtest_force_shared_crt` is one of GoogleTest's own options (C3), set before it's read. It stops a C runtime mismatch on Windows and does nothing elsewhere.

The first configure downloads; later ones reuse `_deps/`. Delete the build folder and it downloads again.

## The test

```cpp
#include "greet.hpp"

#include <gtest/gtest.h>

TEST(Greet, GreetsTheWorld) {
  EXPECT_EQ(greet("world"), "Hello, world");
}

TEST(Greet, GreetsChris) {
  EXPECT_EQ(greet("Chris"), "Hello, Chris");
}
```

No `main`: linking `GTest::gtest_main` provides one that runs every `TEST`.

## Registering with CTest

```cmake
enable_testing()
include(GoogleTest)

add_executable(greet_tests greet_test.cpp)
target_link_libraries(greet_tests PRIVATE greet GTest::gtest_main)
gtest_discover_tests(greet_tests)
```

You could write `add_test(NAME greet COMMAND greet_tests)`, and it would work, as **one** CTest test. Add a third `TEST` and CTest wouldn't know.

`gtest_discover_tests` (from the `GoogleTest` module) instead runs `greet_tests --gtest_list_tests` after each build and registers every `TEST` it finds:

```text
1/2 Test #1: Greet.GreetsTheWorld .............   Passed    0.01 sec
2/2 Test #2: Greet.GreetsChris ................   Passed    0.01 sec
```

So `ctest -R Chris` runs one `TEST`, and a new `TEST` appears without touching CMake.

## Red

Break `greet()` again (`"Hi, "`), rebuild, run with `--output-on-failure`:

```text
Expected equality of these values:
  greet("world")
    Which is: "Hi, world"
  "Hello, world"
```

Compare with the message you wrote by hand in C5.

## Break it on purpose

- Link `GTest::gtest` instead of `GTest::gtest_main`. What's missing, and at which step does it fail?
- Replace `gtest_discover_tests` with a single `add_test`. How many tests does `ctest` report now? Break one `TEST`: what does `ctest -R` let you filter?
- Change `GIT_TAG` to a tag that doesn't exist and configure in a fresh build folder.

## What you learned

- `FetchContent` downloads a dependency at configure time and adds it like a subdirectory. Pin a tag.
- `GTest::gtest_main` gives you `main`; `gtest_discover_tests` registers each `TEST` with CTest.
- A framework's failure message is worth having.

## Exercises

1. Link `GTest::gmock` too and replace one `EXPECT_EQ` with `EXPECT_THAT(greet("world"), testing::StartsWith("Hello"))` (include `<gmock/gmock.h>`).
2. Look inside `build/c06/_deps/`. Find GoogleTest's own `CMakeLists.txt` and the `option(...)` lines in it.

Next: [C7 · Presets](c07-presets.md).
