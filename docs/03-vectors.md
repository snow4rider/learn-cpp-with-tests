# 03 · Vectors and `span`

Code: `code/ch03_vectors/`

Go has arrays and slices. C++ has `std::array` (fixed size), `std::vector` (growable) and, since C++20, `std::span` (a *view* of any contiguous run of elements, like a Go slice that doesn't own anything).

This chapter also introduces **GoogleMock matchers**, the `EXPECT_THAT` style, which makes tests about collections far more readable.

## Red: `sum`

```cpp
TEST(Sum, AddsUpAVector) {
  const std::vector<int> numbers{1, 2, 3, 4, 5};
  EXPECT_EQ(sum(numbers), 15);
}
```

Signature:

```cpp
int sum(std::span<const int> numbers);
```

Why `span<const int>` instead of `const std::vector<int>&`? Because now callers can pass a vector, a `std::array`, a C array, or a *slice of a vector* without copying. Same trick as `string_view`.

Stub it to return `0`, watch it fail (`Which is: 0` vs `15`), then:

```cpp
int sum(std::span<const int> numbers) {
  int total = 0;
  for (int n : numbers) total += n;
  return total;
}
```

Green.

## Empty input

```cpp
TEST(Sum, EmptyIsZero) {
  EXPECT_EQ(sum({}), 0);
}
```

`{}` converts to an empty span. Passes. Edge cases first: they're where the bugs live.

## Refactor

The standard library already has this:

```cpp
#include <numeric>

int sum(std::span<const int> numbers) {
  return std::accumulate(numbers.begin(), numbers.end(), 0);
}
```

Tests still green, one line, no hand-rolled loop. (Gotcha: the `0` is an `int`, so the total is `int`. Pass `0.0` for doubles, or you'll silently truncate. Worth a test in the exercises.)

## Red: `sum_all_tails`

Now we want, for each inner vector, the sum of everything *except its first element*:

```cpp
using ::testing::ElementsAre;

TEST(SumAllTails, SumsEverythingButTheFirstElementOfEach) {
  EXPECT_THAT(sum_all_tails({{1, 2}, {0, 9}}), ElementsAre(2, 9));
}
```

`EXPECT_THAT(value, matcher)` is GoogleMock's way of saying "this value should look like that". `ElementsAre(2, 9)` checks size *and* each element, and failure output shows the whole actual vector. That's far better than a loop of `EXPECT_EQ`s.

That's why this chapter's `CMakeLists.txt` uses `TEST_LIBS GTest::gmock_main`; matchers live in gMock.

Green:

```cpp
std::vector<int> sum_all_tails(const std::vector<std::vector<int>>& groups) {
  std::vector<int> totals;
  totals.reserve(groups.size());
  for (const auto& group : groups) {
    totals.push_back(sum(std::span<const int>(group).subspan(1)));
  }
  return totals;
}
```

## The crash you didn't test for

Run it with an empty inner vector. `subspan(1)` on an empty span is undefined behaviour. So add the test:

```cpp
TEST(SumAllTails, EmptyVectorGivesZero) {
  EXPECT_THAT(sum_all_tails({{}, {3, 4, 5}}), ElementsAre(0, 9));
}
```

(That second element is 4 + 5, the tail of `{3, 4, 5}`.) Make it pass with a guard:

```cpp
totals.push_back(group.empty() ? 0 : sum(std::span<const int>(group).subspan(1)));
```

Run this test *before* adding the guard. It crashes (on GCC 13 with the `asan` preset you get an AddressSanitizer SEGV report pointing into `std::accumulate`). A crash with a stack trace beats a silently wrong answer, and sanitizers earn their keep here.

## What you learned

- `std::vector`, `std::span`, and when to take each.
- `std::accumulate`, and the type of its initial value matters.
- gMock matchers: `EXPECT_THAT(x, ElementsAre(...))`.
- Slicing something that might be empty is a bug magnet; write the empty test.

## Exercises

1. `sum_all(const std::vector<std::vector<int>>&)` returning each group's *full* sum.
2. Add a `sum` for `double`. Notice the `accumulate` gotcha above, and write a test that catches it.
3. Replace `ElementsAre` with `ElementsAre(Gt(1), Lt(100))` style matchers to check ranges rather than exact values.
