# C5 · CTest: tests without a framework

Your work: `exercises/cmake/c05_ctest/` · Answer key: `code/cmake/c05_ctest/`

> **Your turn.** The folder has the `greet` library. Write:
>
> - `greet_test.cpp`: a program that **exits 0 when `greet` behaves and non-zero when it doesn't**, printing what it expected and what it got;
> - a `CMakeLists.txt` that builds it and registers two tests with CTest: one for `"world"` and one for `"Chris"`.
>
> **Check:**
>
> ```sh
> cmake -S exercises/cmake/c05_ctest -B build/c05
> cmake --build build/c05
> ctest --test-dir build/c05
> ```
>
> Then break `greet()` on purpose and watch `ctest` go red.
>
> **You'll need:** `enable_testing`, `add_test`. No GoogleTest yet.

This is where the rest of the book starts: a test you can run with one command, and see fail. Before reaching for a framework, look at what a test *is* to CMake.

## A test is a program

To CTest, a test is a command. **Exit code 0 is a pass; anything else is a failure.** That's the whole contract. GoogleTest, Catch2, a shell script: underneath, they all end in an exit code.

So the simplest possible test:

```cpp
#include "greet.hpp"

#include <iostream>

// Usage: greet_test <name> <expected>. Exit code 0 is a pass, anything else a failure.
int main(int argc, char* argv[]) {
  if (argc != 3) {
    std::cerr << "usage: greet_test <name> <expected>\n";
    return 2;
  }
  const std::string got = greet(argv[1]);
  if (got != argv[2]) {
    std::cerr << "expected \"" << argv[2] << "\", got \"" << got << "\"\n";
    return 1;
  }
  return 0;
}
```

It takes the input and the expected answer as arguments, so one program can run several cases.

## Registering tests

```cmake
enable_testing()

add_executable(greet_test greet_test.cpp)
target_link_libraries(greet_test PRIVATE greet)

add_test(NAME GreetsTheWorld COMMAND greet_test world "Hello, world")
add_test(NAME GreetsChris COMMAND greet_test Chris "Hello, Chris")
```

- `enable_testing()` turns CTest on for this folder and below. Without it, `add_test` is silently ignored.
- `add_test(NAME … COMMAND …)`: when `COMMAND` names a target, CMake substitutes the built program's real path, wherever and whatever the build put it.

## Running them

```sh
ctest --test-dir build/c05
```

```text
    Start 1: GreetsTheWorld
1/2 Test #1: GreetsTheWorld ...................   Passed    0.00 sec
    Start 2: GreetsChris
2/2 Test #2: GreetsChris ......................   Passed    0.00 sec

100% tests passed, 0 tests failed out of 2
```

CTest doesn't build anything: run `cmake --build` first.

## Red

Change `greet.cpp` to say `"Hi, "`, rebuild and run with `--output-on-failure`, which prints a failing test's output:

```sh
cmake --build build/c05 && ctest --test-dir build/c05 --output-on-failure
```

```text
expected "Hello, world", got "Hi, world"
expected "Hello, Chris", got "Hi, Chris"
0% tests passed, 2 tests failed out of 2
```

Red, for the right reason, with a message that tells you what went wrong. Fix it back.

## Useful flags

```sh
ctest --test-dir build/c05 -R Chris          # only tests whose name matches a regex
ctest --test-dir build/c05 -N                # list tests, don't run them
ctest --test-dir build/c05 -V                # verbose: all output, pass or fail
ctest --test-dir build/c05 -j 8              # run up to 8 tests at once
ctest --test-dir build/c05 --rerun-failed    # only what failed last time
```

## Break it on purpose

- Make your test program `return 0;` on every path. Break `greet()` again. `ctest` says green. **A test that can't fail isn't a test**: this is why the book always makes you watch it fail first.
- Delete `enable_testing()`. What does `ctest` say now?
- Give `add_test` the wrong expected text. Which test fails, and is the message clear enough to fix it without opening the code?

## What you learned

- To CTest a test is a command, and the exit code is the verdict.
- `enable_testing()`, `add_test(NAME … COMMAND …)`, and `ctest` with `-R`, `-N`, `--output-on-failure`.
- Red first, even without a framework.

## Exercises

1. Add a test for an empty name. What should `greet("")` return? Decide, write the test, watch it.
2. Add `set_tests_properties(GreetsChris PROPERTIES WILL_FAIL TRUE)`, then break `greet()` on purpose. Which test passes now, and when would you ever want that?

Next: [C6 · FetchContent and GoogleTest](c06-fetchcontent-googletest.md).
