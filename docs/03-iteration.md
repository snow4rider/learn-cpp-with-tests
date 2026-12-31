# 03 · Iteration

Your work: `exercises/ch03_iteration/` · Answer key: `code/ch03_iteration/`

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

## Your turn

Now write the tests yourself, then the code, without copying from the walkthrough. The build already expects these files in `exercises/ch03_iteration/`: `repeat_test.cpp`, `repeat.hpp`, `repeat.cpp`.

**Behaviour:** A function that repeats some text a given number of times. Decide what repeating zero times gives, and what a negative count means.

**Think about:** The boundaries: zero, one, many, and a count that makes no sense.

**You'll need:** `EXPECT_EQ` and `EXPECT_THROW(statement, ExceptionType)`. Assert the exception *type*: `EXPECT_ANY_THROW` can be fooled by an unrelated failure. Stuck on one of these? Look back at that part of the walkthrough, then write your own tests.

Choose your own function and class names: the chapter shows mine, so your tests will differ from mine, and that is fine. Red, green, refactor. Peek at the answer key last.

## Break it on purpose

Tests are only meaningful if they *can fail*. Once everything is green, sabotage your own implementation in each way below, **one at a time**, and run the tests. Every sabotage should turn at least one test red. If one stays green, you have found a hole: write the test that catches it, then undo the sabotage.

- Ignore the count and repeat once.
- Repeat one time too few.
- Delete the negative-count check. (If this one survives, check whether you used `EXPECT_ANY_THROW`: it can be satisfied by an unrelated failure, such as the string refusing to allocate an enormous size.)
- Repeat only the first character of the text.

One more check: Is there a test for each boundary (zero, one, many, negative)? Does the failure message for each say what was wrong?

## What you learned

- `for`, and the `i < count` loop shape.
- `std::string_view` for read-only text inputs.
- `EXPECT_THROW(statement, ExceptionType)`.
- Reserve capacity when you know the size.

## Exercises

1. Write a test for `repeat("abc", 1)`.
2. Rewrite `repeat` using `std::fill_n` or `std::generate_n`. Do the tests still pass? (They should; that's the point.)
3. Take `count` as `std::size_t` instead. What happens to `repeat("x", -1)`? Should your negative-input test still exist?
