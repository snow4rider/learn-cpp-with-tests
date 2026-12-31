# 10 · Concurrency

Your work: `exercises/ch10_concurrency/` · Answer key: `code/ch10_concurrency/`

Go has goroutines and channels. C++ has threads, futures, and a lot of rope. We'll use the friendliest tool, `std::async`, to make a slow function fast, and we'll use a sanitizer to check we didn't hurt ourselves.

## The job

A function that takes a list of URLs and tells you which are reachable. Checking one URL takes time, so checking a hundred one after another is painfully slow. The checker itself is injected (chapter 08 again), so tests never touch the network:

```cpp
using UrlChecker = std::function<bool(const std::string&)>;

std::map<std::string, bool> check_websites(const UrlChecker& check,
                                           const std::vector<std::string>& urls);
```

## Red: behaviour first

```cpp
bool fake_checker(const std::string& url) { return url != "waat://furhurterwe.geds"; }

TEST(CheckWebsites, ReportsEachUrl) {
  const std::vector<std::string> urls{"http://google.com", "http://blog.gypsydave5.com",
                                      "waat://furhurterwe.geds"};

  const auto results = check_websites(fake_checker, urls);

  ASSERT_EQ(results.size(), 3u);
  EXPECT_TRUE(results.at("http://google.com"));
  EXPECT_TRUE(results.at("http://blog.gypsydave5.com"));
  EXPECT_FALSE(results.at("waat://furhurterwe.geds"));
}
```

Get this green with a **boring serial loop** first. Make it right, then make it fast.

## Red: speed

```cpp
TEST(CheckWebsites, ChecksInParallel) {
  std::vector<std::string> urls;
  for (int i = 0; i < 100; ++i) urls.push_back("http://example.com/" + std::to_string(i));

  const auto slow_checker = [](const std::string&) {
    std::this_thread::sleep_for(20ms);
    return true;
  };

  const auto start = std::chrono::steady_clock::now();
  const auto results = check_websites(slow_checker, urls);
  const auto elapsed = std::chrono::steady_clock::now() - start;

  EXPECT_EQ(results.size(), 100u);
  EXPECT_LT(elapsed, 1s);  // serial would take ~2 s
}
```

100 URLs × 20 ms = about 2 s serially. Against the serial version, this fails:

```
[ RUN      ] CheckWebsites.ChecksInParallel
code/ch10_concurrency/checker_test.cpp:44: Failure
Expected: (elapsed) < (1s), actual: 2017943663ns vs 1s

[  FAILED  ] CheckWebsites.ChecksInParallel (2018 ms)
```

(Timing tests are inherently a bit fragile. We pick a generous 1 s bound, because the aim is "clearly parallel", not "fast on my laptop".)

## Green: `std::async`

```cpp
std::vector<std::future<std::pair<std::string, bool>>> pending;
for (const auto& url : urls) {
  pending.push_back(std::async(std::launch::async, [&check, url] {
    return std::pair<std::string, bool>{url, check(url)};
  }));
}

std::map<std::string, bool> results;
for (auto& f : pending) {
  results.insert(f.get());
}
return results;
```

- `std::async(std::launch::async, f)` runs `f` on another thread and returns a `std::future`. **Say `std::launch::async` explicitly**; without it, the implementation may run the task lazily on your own thread.
- `f.get()` waits for the result.
- Each task *returns* its answer; none writes to the shared map. **Only one thread ever touches `results`**, so there are no locks. Compare the tempting alternative: every task doing `results[url] = check(url)` on a shared `std::map`, which is a data race (undefined behaviour), and will usually *pass your tests* anyway. Race conditions are the bugs tests are worst at finding.

## Refactor

Nothing structural. We made `check` a `const&` captured by reference; that is safe because every future is waited on before `check_websites` returns. The checker must also be safe to call from many threads at once, and the header says so.

## Ask the machine: ThreadSanitizer

Don't trust your reasoning, run the detector:

```sh
cmake --preset dev -DLCT_TSAN=ON && cmake --build --preset dev && ctest --preset dev
```

Clean run = no races observed. (This checks *your* code. Run plain `cmake --preset dev` afterwards to turn the sanitizer off again. `cmake --preset tsan` does the same for the finished answer key.) Now deliberately break it (write to the map from inside the lambda) and run again. TSan names the two conflicting accesses. That's the difference between "I think it's fine" and "a tool checked".

A sanitizer only catches races that *happen during the run*. Passing is evidence, not proof.

## Honest limits

One thread per URL is fine for 100 URLs and ruinous for 100,000. In libstdc++ and libc++, `std::async` starts a thread per call with no pool and no limit (MSVC's implementation behaves differently, so this varies by toolchain). Real code would use a bounded pool (a future `std::execution`, or a library). We kept the chapter small to teach the idea (return values, don't share state) rather than the infrastructure.

## Your turn

Now write the tests yourself, then the code, without copying from the walkthrough. The build already expects these files in `exercises/ch10_concurrency/`: `checker_test.cpp`, `checker.hpp`, `checker.cpp`.

**Behaviour:** A function that checks a list of URLs concurrently and reports which are reachable. The thing that actually checks one URL is passed in, so tests never touch the network.

**Think about:** Two separate claims: it gets the right answers, and it is actually concurrent. Can one test prove both?

**You'll need:** `std::async`, `std::future`, a fake checker function passed in, and `std::chrono` for timing. Stuck on one of these? Look back at that part of the walkthrough, then write your own tests.

Choose your own function and class names: the chapter shows mine, so your tests will differ from mine, and that is fine. Red, green, refactor. Peek at the answer key last.

## Break it on purpose

Tests are only meaningful if they *can fail*. Once everything is green, sabotage your own implementation in each way below, **one at a time**, and run the tests. Every sabotage should turn at least one test red. If one stays green, you have found a hole: write the test that catches it, then undo the sabotage.

- Check the URLs one at a time instead of concurrently (one way: `std::launch::deferred`). It still gets the right answers. Which of your tests notices?
- Invert every result.

One more check: Does your speed test fail for a serial version while your answer test still passes? Why do you want both?

## What you learned

- `std::async`, `std::future`, `std::launch::async`.
- Return values instead of sharing mutable state.
- Make it right, *then* make it fast, with a test pinning "right".
- ThreadSanitizer finds races your tests can't.

## Exercises

1. Break it with a shared-map write and run with TSan on, as above. Read the report. Then fix it with a `std::mutex` and compare: which version is simpler? Which scales better?
2. Test the checker throws. What happens to the exception in an `async` task? (Hint: `f.get()`.)
3. Limit concurrency to 8 at a time. How would you test that limit?
