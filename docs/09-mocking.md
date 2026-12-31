# 09 · Mocking

Your work: `exercises/ch09_mocking/` · Answer key: `code/ch09_mocking/`

We'll write a countdown that prints `3`, `2`, `1`, `Go!` with a one-second pause between numbers. The tests must not take three real seconds. We'll fix that with a **test double**, and use GoogleMock to build one.

## The requirement

```
3
2
1
Go!
```

Combining chapter 08's trick (inject the output stream) with a new dependency: **time**.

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
code/ch09_mocking/countdown_test.cpp:61: Failure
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

## Your turn

Now write the tests yourself, then the code, without copying from the walkthrough. The build already expects these files in `exercises/ch09_mocking/`: `countdown_test.cpp`, `countdown.hpp`, `countdown.cpp`.

**Behaviour:** A countdown that prints 3, 2, 1, then Go!, pausing between numbers. Your tests must not actually wait. Order matters: print, pause, print, pause, print, pause, then Go!.

**Think about:** How do you test timing without time? And how do you check *order*, not just counts?

**You'll need:** gMock (`MOCK_METHOD`, `StrictMock`, `EXPECT_CALL`; your stub already links `GTest::gmock_main`). **Hint:** to check order, let one fake record both the writes and the pauses in a single log, flushing after each number so every write is visible. Stuck on one of these? Look back at that part of the walkthrough, then write your own tests.

Choose your own function and class names: the chapter shows mine, so your tests will differ from mine, and that is fine. Red, green, refactor. Peek at the answer key last.

## Break it on purpose

Tests are only meaningful if they *can fail*. Once everything is green, sabotage your own implementation in each way below, **one at a time**, and run the tests. Every sabotage should turn at least one test red. If one stays green, you have found a hole: write the test that catches it, then undo the sabotage.

- Never pause between numbers.
- Forget the final Go!.
- Start counting from 2.
- Print all three numbers first, then do all three pauses. This is the order check: is it caught?

One more check: Would your tests fail if the same events happened in the wrong order, and not only if the counts were wrong?

## What you learned

- Test doubles (mocks, spies) replace slow or non-deterministic dependencies.
- `MOCK_METHOD`, `EXPECT_CALL`, `Times`, `StrictMock` vs `NiceMock`.
- Check **order** when order is the behaviour.
- `RealSleeper` is trivial and, deliberately, untested: the less logic in it, the less you miss.

## Exercises

1. Make the number of seconds configurable. Test-drive it.
2. Use `::testing::InSequence` with two mocks (`MockSleeper` and a `MockWriter`) instead of the spy. Which version reads better?
3. Make the sleep duration a `std::chrono::duration` parameter of `Sleeper::sleep`, and assert on the *value* it's called with using `EXPECT_CALL(sleeper, sleep(1s))`.
