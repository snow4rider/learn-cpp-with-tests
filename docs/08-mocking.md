# 08 · Mocking

Code: `code/ch08_mocking/`

We'll write a countdown that prints `3`, `2`, `1`, `Go!` with a one-second pause between numbers. The tests must not take three real seconds. We'll fix that with a **test double**, and use GoogleMock to build one.

## The requirement

```
3
2
1
Go!
```

Combining chapter 07's trick (inject the output stream) with a new dependency: **time**.

## Start small, and notice the problem

First slice, with no sleeping at all:

```cpp
TEST(Countdown, PrintsThreeTwoOneGo) {
  std::ostringstream out;
  countdown(out);
  EXPECT_EQ(out.str(), "3\n2\n1\nGo!\n");
}
```

Green with a loop and some output. Now add the pause, `std::this_thread::sleep_for(1s)`, and the test takes 3 seconds. Multiply that by a few hundred tests and nobody runs them any more.

## Make time injectable

Pull the sleep behind an interface:

```cpp
struct Sleeper {
  virtual ~Sleeper() = default;
  virtual void sleep() = 0;
};

void countdown(std::ostream& out, Sleeper& sleeper);
```

Production code passes a `RealSleeper` that calls `sleep_for(1s)`. Tests pass a fake.

## Using GoogleMock

```cpp
class MockSleeper : public Sleeper {
 public:
  MOCK_METHOD(void, sleep, (), (override));
};

TEST(Countdown, PrintsThreeTwoOneGo) {
  std::ostringstream out;
  StrictMock<MockSleeper> sleeper;
  EXPECT_CALL(sleeper, sleep()).Times(3);

  countdown(out, sleeper);

  EXPECT_EQ(out.str(), "3\n2\n1\nGo!\n");
}
```

`MOCK_METHOD(return, name, (args), (specifiers))` generates a fake implementation. `EXPECT_CALL(...).Times(3)` states how often it must be called. `StrictMock` turns *unexpected* calls into failures; the default mock only warns, `NiceMock` stays silent.

(This chapter's CMake uses `GTest::gmock_main` instead of `gtest_main`; that is the only change needed.)

## The test that checks ordering

Passing with three sleeps isn't enough. A buggy version that sleeps three times *after* printing everything would also pass, and wouldn't be a countdown at all. We care about **order**: write, sleep, write, sleep, write, sleep, write.

The test records both kinds of event in one shared log:

```cpp
class SpyAll : public Sleeper {
 public:
  void sleep() override { log.push_back("sleep"); }
  std::vector<std::string> log;
};
```

A tiny `std::stringbuf` subclass logs `"write"` every time the stream is flushed (so the code under test flushes after each number, which is what you'd want anyway: a countdown that buffers is no countdown). Then:

```cpp
const std::vector<std::string> expected{"write", "sleep", "write", "sleep",
                                        "write", "sleep", "write"};
EXPECT_EQ(spy.log, expected);
```

Red: a version that never sleeps between numbers fails with a readable diff:

```
[ RUN      ] Countdown.SleepsBetweenWritesInOrder
code/ch08_mocking/countdown_test.cpp:61: Failure
Expected equality of these values:
  spy.log
    Which is: { "write", "write", "write", "write" }
  expected
    Which is: { "write", "sleep", "write", "sleep", "write", "sleep", "write" }

[  FAILED  ] Countdown.SleepsBetweenWritesInOrder (0 ms)
```

Green:

```cpp
void countdown(std::ostream& out, Sleeper& sleeper) {
  for (int i = 3; i > 0; --i) {
    out << i << '\n' << std::flush;  // flush so each number appears *before* we sleep
    sleeper.sleep();
  }
  out << "Go!\n" << std::flush;
}
```

## Refactor

We first wrote `std::endl`; `clang-tidy` flagged it, since `endl` is `'\n'` plus a flush in disguise. Saying `'\n' << std::flush` states your intent. Tests stayed green.

## Mocks vs spies, and a warning

The first test is a *mock*: it verifies "this call happened N times". The second uses a hand-written *spy*: it records and you inspect afterwards. gMock can also check order (`InSequence`), but a hand-rolled spy was clearer here.

Be careful. Tests coupled to every internal call break whenever you refactor, even though behaviour hasn't changed. Mock the *boundaries* (time, network, disk), not your own internals. If you need ten `EXPECT_CALL`s to test one function, that function wants to be several functions.

## What you learned

- Test doubles (mocks, spies) replace slow or non-deterministic dependencies.
- `MOCK_METHOD`, `EXPECT_CALL`, `Times`, `StrictMock` vs `NiceMock`.
- Check **order** when order is the behaviour.
- `RealSleeper` is trivial and, deliberately, untested: the less logic in it, the less you miss.

## Exercises

1. Make the number of seconds configurable. Test-drive it.
2. Use `::testing::InSequence` with two mocks (`MockSleeper` and a `MockWriter`) instead of the spy. Which version reads better?
3. Make the sleep duration a `std::chrono::duration` parameter of `Sleeper::sleep`, and assert on the *value* it's called with using `EXPECT_CALL(sleeper, sleep(1s))`.
