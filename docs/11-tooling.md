# 11 · Tooling: sanitizers, clang-tidy, and CI

Tests tell you the behaviour you thought of is right. These tools hunt for the problems you *didn't* think of.

## Sanitizers

Compile with extra runtime checks. You've already met them in chapters 04 and 10.

| preset | catches |
|--------|---------|
| `asan` | out-of-bounds, use-after-free, leaks (AddressSanitizer) and signed overflow, bad shifts, null deref... (UBSan) |
| `tsan` | data races (ThreadSanitizer) |

```sh
cmake --preset asan && cmake --build --preset asan && ctest --preset asan
cmake --preset tsan && cmake --build --preset tsan && ctest --preset tsan
```

UBSan is set to stop the test on the first finding (`-fno-sanitize-recover=all`). By default it only prints a message and carries on, which ctest would hide behind a green result.

The `asan` and `tsan` presets run on the answer key. To point them at your own work, configure the `dev` preset with `-DLCT_SANITIZE=ON` (or `-DLCT_TSAN=ON`); run plain `cmake --preset dev` afterwards to turn it off.

ASan and TSan **can't be combined** in one build, so they're separate presets. Both slow things down 2–10×, so they're for tests, not production.

**Rule of thumb:** if a test crashed once for a mysterious reason, run it under ASan before you debug by staring.

## clang-tidy

A linter that understands C++. We ship a `.clang-tidy` config and an opt-in switch:

```sh
CC=clang CXX=clang++ cmake -S . -B build/tidy -DLCT_CLANG_TIDY=ON -DLCT_SOLUTIONS=ON
cmake --build build/tidy
```

We ran it on this very repo while writing the book. It found real things:

- `performance-avoid-endl` in the countdown (we fixed it; see chapter 09).
- `modernize-use-nodiscard`: `Shape::area()` and `perimeter()` should be `[[nodiscard]]`, since calling them and ignoring the result is always a bug.
- `readability-braces-around-statements` in the dictionary.
- `bugprone-unchecked-optional-access` in the dictionary tests. Mixed result: in `SearchFindsAKnownWord` it's a **false positive** (`ASSERT_TRUE(found.has_value())` guards it, but tidy doesn't understand gtest macros). In two other tests we really did dereference `dict.search(...)` unchecked, so we fixed those by comparing the optional directly (`EXPECT_EQ(dict.search("test"), "first")`). Knowing which warnings to silence is a skill: decide per finding, with a comment saying why.
- `performance-unnecessary-value-param` on `Dictionary::add` and `modernize-use-emplace` in the countdown test. Worth a look; judge each.

Triaging that output is exercise 1.

## Continuous integration

`.github/workflows/ci.yml` runs on every push:

1. GCC `dev` (chapter 00 plus your exercises) and `solutions` (the full answer key), C++23, warnings as errors
2. GCC with `asan`
3. GCC with `tsan`
4. Clang `solutions` build + tests (chapter 06 is skipped automatically if its standard library lacks `std::expected`)
5. Every Part C answer key (`code/cmake/c*`) configured, built and tested on its own, plus C7 through its presets

On your own fork, the `dev` job treats warnings as errors, so a half-finished exercise (an unused parameter in a stub, say) turns CI red. That is CI doing its job: fix the warning, or push when you are green.

Nothing exotic: it calls the same presets you run locally. If it passes on your machine with the presets, it should pass in CI, and **that's the whole reason for presets.**

> The sanitizer jobs lower ASLR entropy first (`vm.mmap_rnd_bits=28`), because GitHub's runners otherwise break GCC's sanitizers. That workflow has never actually run: we couldn't push from where we wrote it.
>
> We verified these configurations locally on GCC 13 and Clang 18. We did not test MSVC, and CI doesn't include it. Treat Windows as unverified.

## Where to go next

You now have the whole loop: write a test, watch it fail, make it pass, refactor, and let tools check the rest. Ideas for taking it further:

- **Google Benchmark** for performance tests (the Go book's iteration chapter uses benchmarks).
- **Property-based testing** (e.g. RapidCheck) for "for all inputs" claims.
- **Death tests**: `EXPECT_DEATH` for code that must crash on contract violations.
- Rewrite an earlier chapter using `std::ranges` or concepts, with your tests as the safety net.

## Exercises

1. Run clang-tidy yourself. Fix the genuine findings (`[[nodiscard]]`, braces) one by one, re-running the tests after each. Suppress the false positive with a comment explaining why.
2. Add a CI job with `-DLCT_CXX_STANDARD=20` to cover older compilers. What do you learn when one fails?
3. Add `--gtest_repeat=100 --gtest_shuffle` to a CI step. Does it flush out any order dependence or flakiness? (It's a cheap way to test your tests.)
