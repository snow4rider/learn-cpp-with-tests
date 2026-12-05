# 01 · Integers

Code: `code/ch01_integers/`

We write `add`. Small on purpose: this chapter is about the *rhythm* of red, green, refactor, and about how header and source files fit together.

## Red

Write the test first (`integers_test.cpp`):

```cpp
#include "integers.hpp"

#include <gtest/gtest.h>

TEST(Integers, AddsTwoNumbers) {
  EXPECT_EQ(add(2, 2), 4);
}
```

Create empty `integers.hpp` and `integers.cpp` files first (CMake refuses to build a chapter whose source files don't exist, exactly as in chapter 00). Now it doesn't compile, because `add` doesn't exist:

```
error: 'add' was not declared in this scope
```

A compile error counts as a failing test. Now write the *minimum* to get a real test failure: declare the function and return something wrong.

```cpp
// integers.hpp
#pragma once

int add(int a, int b);
```

```cpp
// integers.cpp
#include "integers.hpp"

int add(int, int) { return 0; }
```

```
Failure
Expected equality of these values:
  add(2, 2)
    Which is: 0
  4
```

This is the step people skip. Don't. It proves the test can fail and that the message is useful.

## Green

```cpp
int add(int a, int b) {
  return a + b;
}
```

Passes.

## Another test

```cpp
TEST(Integers, AddsNegativeNumbers) {
  EXPECT_EQ(add(-1, 1), 0);
}
```

It passes immediately. That's fine, since it documents behaviour. It's also a reminder: a test that is green the moment you write it deserves a second look. Ask "what would make this fail?" (answer: `return a;`, so it's worth having).

## Refactor

Nothing to clean up. Resist the urge to make it clever. One optional tweak: if you want `add` usable in compile-time contexts, mark it `constexpr`, which means it has to live in the header:

```cpp
constexpr int add(int a, int b) { return a + b; }
static_assert(add(2, 2) == 4);
```

`static_assert` is a test that runs *at compile time*. Neat, but the GoogleTest version is the one that tells you what went wrong, so keep that too.

## What you learned

- `EXPECT_*` records a failure and keeps going; `ASSERT_*` stops the test. Use `ASSERT_` when continuing would crash.
- Headers declare, `.cpp` files define. A header is included in many places, so it must be safe to include many times (`#pragma once`).
- Write the failing test, *see it fail for the right reason*, then fix.

## Exercises

1. Add `subtract` the same way (test first!).
2. What does `add(INT_MAX, 1)` do? Look up *undefined behaviour* for signed overflow, then run the `asan` preset with that test. UBSan stops the test with `runtime error: signed integer overflow`. Why is that more useful than a wrong answer?
3. Make `add` a template over any arithmetic type. Which of your tests change?
