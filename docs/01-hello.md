# 01 · Hello, world: your first red bar

Your work: `exercises/ch01_hello/` · Answer key: `code/ch01_hello/`

## Red

The rule of this book: **the test comes first, and you watch it fail.** A test you never saw fail might not test anything.

Here's the test (`hello_test.cpp`):

```cpp
#include "hello.hpp"

#include <gtest/gtest.h>

TEST(Hello, SaysHelloWorld) {
  EXPECT_EQ(hello(), "Hello, world");
}
```

`TEST(Suite, Name)` declares a test. `EXPECT_EQ(actual, expected)` checks equality and, if it fails, prints both values.

Build it with `hello.cpp` missing. CMake refuses:

```text
CMake Error at cmake/Chapter.cmake:
  ch01_hello: found your test, now create hello.cpp next to it (it can start
  empty). That missing file is your first red bar.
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

## Your turn

Now write the test yourself, then the code, without copying from the walkthrough. The build already expects these files in `exercises/ch01_hello/`: `hello_test.cpp`, `hello.hpp`, `hello.cpp`.

**Behaviour:** A function `hello()` that returns `"Hello, world"`.

**Think about:** What does the failure look like *before* the code exists? Watch for three different reds: a missing file, a compile error, a wrong answer.

**You'll need:** `TEST(Suite, Name)` and `EXPECT_EQ(actual, expected)` from GoogleTest, and the commands from chapter 00.

Red, green, refactor. Peek at the answer key last.

## What you learned

- `TEST(Suite, Name)` declares a test; `EXPECT_EQ` prints both values when it fails.
- A **header** declares, a **source file** defines.
- A missing file and a compile error are red bars too.
- Red first. Always.

## Exercises

1. Add a second test, `TEST(Hello, GreetsAPerson)`, for `hello("Chris")` returning `"Hello, Chris"`. What happens to your first test? (Hint: overloads.)
2. Delete `hello.cpp` again and rebuild. Read the message, then put it back.
