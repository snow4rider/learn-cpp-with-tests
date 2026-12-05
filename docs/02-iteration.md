# 02 · Iteration

Code: `code/ch02_iteration/`

C++ has `for`, `while` and range-`for`. Today we use a plain `for` to repeat a string, and we meet `string_view` and testing for exceptions.

## Red

```cpp
TEST(Repeat, RepeatsACharacterFiveTimes) {
  EXPECT_EQ(repeat("a", 5), "aaaaa");
}
```

Stub it:

```cpp
// repeat.hpp
#pragma once

#include <string>
#include <string_view>

std::string repeat(std::string_view text, int count);
```

```cpp
// repeat.cpp
std::string repeat(std::string_view, int) { return ""; }
```

```
Expected equality of these values:
  repeat("a", 5)
    Which is: ""
  "aaaaa"
```

## Green

```cpp
std::string repeat(std::string_view text, int count) {
  std::string result;
  for (int i = 0; i < count; ++i) {
    result.append(text);
  }
  return result;
}
```

### `string_view`?

The parameter is `std::string_view`, not `const std::string&`. A `string_view` is a pointer plus a length, cheap to copy and happy to accept literals, `std::string`s, and slices without allocating. Rule of thumb: **read-only text parameter → `string_view`**.

## More cases

```cpp
TEST(Repeat, RepeatsAMultiCharacterString) {
  EXPECT_EQ(repeat("ab", 3), "ababab");
}

TEST(Repeat, ZeroTimesGivesEmptyString) {
  EXPECT_EQ(repeat("x", 0), "");
}
```

Both already pass. Good. They pin the behaviour so a refactor can't break it.

## A bad input

What should `repeat("x", -1)` do? A negative count isn't a thing you can do. We choose an exception:

```cpp
TEST(Repeat, NegativeCountThrows) {
  EXPECT_THROW(repeat("x", -1), std::invalid_argument);
}
```

Red: no exception, test fails with `Expected: ... throws an exception of type std::invalid_argument. Actual: it throws nothing.` Green:

```cpp
if (count < 0) {
  throw std::invalid_argument("repeat: count must not be negative");
}
```

Without that guard, a loop with `i < count` would silently return `""`. That's not a crash, but it hides a bug in the caller. Your call as the API designer; the test makes the decision visible.

## Refactor

We know the final size up front, so tell the string:

```cpp
result.reserve(text.size() * static_cast<std::size_t>(count));
```

This avoids repeated reallocation as the string grows. Run the tests: still green. You can only refactor with confidence because the tests exist.

## What you learned

- `for`, and the `i < count` loop shape.
- `std::string_view` for read-only text inputs.
- `EXPECT_THROW(statement, ExceptionType)`.
- Reserve capacity when you know the size.

## Exercises

1. Write a test for `repeat("abc", 1)`.
2. Rewrite `repeat` using `std::views::iota` or `std::fill_n`. Do the tests still pass? (They should; that's the point.)
3. Take `count` as `std::size_t` instead. What happens to `repeat("x", -1)`? Should your negative-input test still exist?
