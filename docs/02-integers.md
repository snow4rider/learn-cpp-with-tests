# 02 · Integers

Your work: `exercises/ch02_integers/` · Answer key: `code/ch02_integers/`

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

Create empty `integers.hpp` and `integers.cpp` files first (CMake refuses to build a chapter whose source files don't exist, exactly as in chapter 01). Now it doesn't compile, because `add` doesn't exist:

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

## Your turn

Now write the tests yourself, then the code, without copying from the walkthrough. The build already expects these files in `exercises/ch02_integers/`: `integers_test.cpp`, `integers.hpp`, `integers.cpp`.

**Behaviour:** A function that adds two integers, including negative numbers.

**Think about:** What would two *different* tests for something this small look like? If both would catch the same bug, one of them is redundant.

**You'll need:** `TEST` and `EXPECT_EQ`, from chapter 01.

Choose your own function and class names: the chapter shows mine, so your tests will differ from mine, and that is fine. Red, green, refactor. Peek at the answer key last.

## Break it on purpose

Tests are only meaningful if they *can fail*. Once everything is green, sabotage your own implementation in each way below, **one at a time**, and run the tests. Every sabotage should turn at least one test red. If one stays green, you have found a hole: write the test that catches it, then undo the sabotage.

- Make it return only the first argument.
- Make it ignore a negative first argument (treat it as zero).

One more check: Do your tests check *different* behaviours, or the same one twice?

## What you learned

- `EXPECT_*` records a failure and keeps going; `ASSERT_*` stops the test. Use `ASSERT_` when continuing would crash.
- Headers declare, `.cpp` files define. A header is included in many places, so it must be safe to include many times (`#pragma once`).
- Write the failing test, *see it fail for the right reason*, then fix.

## Exercises

1. Add `subtract` the same way (test first!).
2. What does `add(INT_MAX, 1)` do? Look up *undefined behaviour* for signed overflow, then run the `asan` preset with that test. UBSan stops the test with `runtime error: signed integer overflow`. Why is that more useful than a wrong answer?
3. Make `add` a template over any arithmetic type. Which of your tests change?
