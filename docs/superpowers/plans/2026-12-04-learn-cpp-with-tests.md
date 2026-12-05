# Learn C++ with Tests Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** A repo of 11 TDD chapters (prose plus passing code) teaching modern C++, CMake and GoogleTest.

**Architecture:** One top-level CMake project. A shared `add_chapter()` helper in `cmake/Chapter.cmake` builds a static lib plus a gtest executable per chapter and registers tests with `gtest_discover_tests`. Prose lives in `docs/`, code in `code/`.

**Tech Stack:** C++23 (C++20-compatible except ch05), CMake 3.21+, GoogleTest/gMock 1.17.0, GCC 13 / Clang 18.

**Spec:** `docs/superpowers/specs/2026-12-04-learn-cpp-with-tests-design.md`

## Global Constraints

- `LCT_CXX_STANDARD` cache var, default `23`; extensions off.
- GoogleTest `v1.17.0` via `FetchContent` (URL zip).
- Targets named `chNN_name` (lib) and `chNN_name_tests` (exe); chapter dirs `code/chNN_name/`; prose `docs/NN-name.md`.
- Warnings `-Wall -Wextra -Wpedantic` on our targets only; `LCT_WARNINGS_AS_ERRORS` option, default OFF.
- Option `LCT_SANITIZE` (ASan+UBSan) for the `asan` preset.
- No `std::print`. No MISRA content. Playful tone; each prose chapter has: goal, red, green, refactor, "what you learned", exercises.
- Every chapter's code must pass `ctest` from a clean clone before delivery.

## Review Focus

- Test discovery at build time breaks under sanitizers: use `DISCOVERY_MODE PRE_TEST`.
- Empty and zero inputs: `repeat("x", 0)` is `""`, `sum({})` is 0, `sum_all_tails` with an empty inner vector gives 0.
- Negative `repeat` count must throw `std::invalid_argument`.
- Wallet overdraft returns an error and leaves the balance unchanged.
- Concurrency chapter must be deterministic: assert result map contents, and use a generous time bound.

---

### Task 1: Scaffold and ch00 setup

**Files:** Create `CMakeLists.txt`, `cmake/Chapter.cmake`, `CMakePresets.json`, `.github/workflows/ci.yml`, `.gitignore`, `code/ch00_setup/{CMakeLists.txt,hello.hpp,hello.cpp,hello_test.cpp}`, `docs/00-setup.md`

**Interfaces:**
- Produces: `add_chapter(<name> [SOURCES ...] TESTS ... [TEST_LIBS ...] [LIBS ...])`; `std::string hello()` returning `"Hello, world"`.

- [ ] **Step 1:** Write `hello_test.cpp`: `TEST(Hello, SaysHelloWorld) { EXPECT_EQ(hello(), "Hello, world"); }`
- [ ] **Step 2:** Configure and build; expected FAIL (missing header or symbol).
- [ ] **Step 3:** Implement `std::string hello()` in `hello.hpp/.cpp`; `add_chapter` links `GTest::gtest_main` by default.
- [ ] **Step 4:** `cmake --preset dev && cmake --build --preset dev && ctest --preset dev` passes.
- [ ] **Step 5:** Write `docs/00-setup.md` (why C++ has no `go test`, FetchContent, presets, red/green demo).

### Task 2: ch01 integers

**Files:** `code/ch01_integers/{integers.hpp,integers.cpp,integers_test.cpp,CMakeLists.txt}`, `docs/01-integers.md`
**Interfaces:** Produces `int add(int, int)`.

- [ ] Test `TEST(Integers, AddsTwoNumbers)`: `EXPECT_EQ(add(2,2), 4)`; also `add(-1,1)==0`.
- [ ] Red, implement, green. Prose covers headers vs sources, `EXPECT` vs `ASSERT`, `constexpr` as a refactor with a `static_assert`.

### Task 3: ch02 iteration

**Files:** `code/ch02_iteration/{repeat.hpp,repeat.cpp,repeat_test.cpp,CMakeLists.txt}`, `docs/02-iteration.md`
**Interfaces:** Produces `std::string repeat(std::string_view, int count)`.

- [ ] Tests: `repeat("a",5)=="aaaaa"`, `repeat("ab",3)=="ababab"`, `repeat("x",0)==""`, `EXPECT_THROW(repeat("x",-1), std::invalid_argument)`.
- [ ] Implement with `reserve` and a loop. Prose covers `string_view`, exceptions in tests, `reserve`.

### Task 4: ch03 vectors and span

**Files:** `code/ch03_vectors/{sum.hpp,sum.cpp,sum_test.cpp,CMakeLists.txt}`, `docs/03-vectors.md`
**Interfaces:** Produces `int sum(std::span<const int>)`; `std::vector<int> sum_all_tails(const std::vector<std::vector<int>>&)`.

- [ ] Tests: `sum({1,2,3,4,5})==15`; `sum({})==0`; `sum_all_tails({{1,2},{0,9}})` has `ElementsAre(2, 9)`; an empty inner vector gives 0.
- [ ] Prose covers `span`, gMock `ElementsAre`, and the `std::accumulate` refactor.

### Task 5: ch04 shapes

**Files:** `code/ch04_shapes/{shapes.hpp,shapes.cpp,shapes_test.cpp,CMakeLists.txt}`, `docs/04-shapes.md`
**Interfaces:** Produces abstract `Shape` (`virtual ~Shape()`, `double area() const`, `double perimeter() const`); `Rectangle(double w,double h)`, `Circle(double r)`, `Triangle(double a,double b,double c)` (three sides, area by Heron's formula).

- [ ] `TEST_P` over `{name, unique_ptr<Shape> factory, expected_area}`: Rectangle 12x6 → 72; Circle 10 → 314.1592653589793 (`EXPECT_NEAR`, 1e-9); Triangle 3-4-5 → 6.
- [ ] Perimeter tests: Rectangle 10x10 → 40; Circle 10 → 2π·10.
- [ ] Prose covers the virtual destructor lesson, `INSTANTIATE_TEST_SUITE_P`, `std::numbers::pi`.

### Task 6: ch05 wallet

**Files:** `code/ch05_wallet/{wallet.hpp,wallet.cpp,wallet_test.cpp,CMakeLists.txt}`, `docs/05-wallet.md`
**Interfaces:** Produces `struct Bitcoin { int value; }`; `enum class WalletError { InsufficientFunds }`; `class Wallet { void deposit(Bitcoin); Bitcoin balance() const; std::expected<void, WalletError> withdraw(Bitcoin); }`.

- [ ] Tests: deposit 10 gives balance 10; withdraw 10 from 20 succeeds and balance is 10; withdraw 100 from 20 returns `InsufficientFunds` and balance stays 20.
- [ ] Prose covers const-ref vs value, why copies surprise Go people, `expected` vs exceptions. Mention the C++20 fallback.

### Task 7: ch06 maps

**Files:** `code/ch06_maps/{dictionary.hpp,dictionary.cpp,dictionary_test.cpp,CMakeLists.txt}`, `docs/06-maps.md`
**Interfaces:** Produces `class Dictionary { std::optional<std::string> search(const std::string&) const; void add(std::string, std::string); void update(const std::string&, std::string); void remove(const std::string&); }`; `add` of an existing word throws `WordExists`, `update` or `remove` of a missing word throws `WordNotFound`.

- [ ] Tests for each: search hit and miss, add duplicate throws, update changes the definition, remove then search is `nullopt`.
- [ ] Prose covers `unordered_map` vs `map`, `operator[]` inserting, `optional`.

### Task 8: ch07 dependency injection

**Files:** `code/ch07_di/{greet.hpp,greet.cpp,greet_test.cpp,CMakeLists.txt}`, `docs/07-dependency-injection.md`
**Interfaces:** Produces `void greet(std::ostream&, std::string_view name)` writing `"Hello, <name>"`.

- [ ] Test with `std::ostringstream`: `greet(out,"Chris")` gives `"Hello, Chris"`. Prose: why not print to `std::cout` directly.

### Task 9: ch08 mocking

**Files:** `code/ch08_mocking/{countdown.hpp,countdown.cpp,countdown_test.cpp,CMakeLists.txt}`, `docs/08-mocking.md`
**Interfaces:** Produces `struct Sleeper { virtual ~Sleeper(); virtual void sleep() = 0; }`; `void countdown(std::ostream&, Sleeper&)` printing `"3\n2\n1\nGo!\n"` with a `sleep()` after each number (3 calls, none after `Go!`); `RealSleeper` calling `std::this_thread::sleep_for(1s)`. Test links `GTest::gmock_main` via `TEST_LIBS`.

- [ ] Tests: output equals `"3\n2\n1\nGo!\n"`; `StrictMock<MockSleeper>` expects exactly 3 `sleep()` calls; an `InSequence` test checks the order is write, sleep, write, sleep, write, sleep, write using a mock `Writer` or a shared call log.
- [ ] Prose covers `MOCK_METHOD`, `StrictMock` vs `NiceMock`, and the dangers of over-mocking.

### Task 10: ch09 concurrency

**Files:** `code/ch09_concurrency/{checker.hpp,checker.cpp,checker_test.cpp,CMakeLists.txt}`, `docs/09-concurrency.md`
**Interfaces:** Produces `using UrlChecker = std::function<bool(const std::string&)>`; `std::map<std::string,bool> check_websites(const UrlChecker&, const std::vector<std::string>&)`, one `std::async(std::launch::async, ...)` per URL. Links `Threads::Threads`.

- [ ] Tests: the result map for 3 URLs matches the fake checker (`"waat://furhurterwe.geds"` false, others true); with 100 URLs and a checker sleeping 20 ms, wall time is < 1 s.
- [ ] Prose covers `async`/`future`, why the shared map isn't written from threads, and running under TSan (leads into ch10).

### Task 11: ch10 tooling, README and SUMMARY

**Files:** `docs/10-tooling.md`, `README.md`, `docs/SUMMARY.md`, `.clang-tidy`

- [ ] Write the tooling chapter (ASan/UBSan/TSan presets, clang-tidy, CI explained), the README (install, quick start, tone) and the SUMMARY index.

### Task 12: Verify and package

- [ ] `git init`, commit; fresh `git clone` into `/tmp`, then run `cmake --preset dev`, build, `ctest --preset dev` with all chapters passing.
- [ ] Run again with the `asan` preset under Clang 18 and GCC 13.
- [ ] Zip as `learn-cpp-with-tests.zip` and send. State clearly: MSVC untested.
