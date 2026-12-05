# 07 · Dependency injection

Code: `code/ch07_di/`

How do you test a function that prints to the screen? Not by reading the screen. You hand it somewhere *else* to print.

## The naive version

```cpp
void greet(std::string_view name) {
  std::cout << "Hello, " << name;
}
```

You can't assert on `std::cout` without redirecting it, which is global state, fragile, and gets messy with parallel tests. The function is hard to test because it's welded to one particular destination.

## Inject the dependency

C++ already has the right abstraction: `std::ostream`. `std::cout` is one; so is `std::ostringstream` (an in-memory stream) and so is a file stream.

Red, written against the API we *wish* existed:

```cpp
TEST(Greet, WritesAGreetingToAnyStream) {
  std::ostringstream out;
  greet(out, "Chris");
  EXPECT_EQ(out.str(), "Hello, Chris");
}
```

Red (with a stub that writes nothing):

```
[ RUN      ] Greet.WritesAGreetingToAnyStream
code/ch07_di/greet_test.cpp:10: Failure
Expected equality of these values:
  out.str()
    Which is: ""
  "Hello, Chris"

[  FAILED  ] Greet.WritesAGreetingToAnyStream (0 ms)
```

Green:

```cpp
void greet(std::ostream& out, std::string_view name) {
  out << "Hello, " << name;
}
```

The stream is taken by non-const **reference**, because writing to it changes it and we don't want a copy (streams can't be copied anyway).

Production code passes `std::cout`:

```cpp
greet(std::cout, "world");
```

Same function, new destination, nothing changed in `greet`. That's all "dependency injection" is: **pass in what you depend on instead of reaching for it.** No framework, no container.

## Refactor

Nothing to clean up: the injection *was* the refactor. Delete the old `std::cout` version once nothing calls it.

## Why it matters

If a function is hard to test, the design is telling you something. Here it said: "I'm too coupled to `cout`." Fixing the *test* problem improved the *design*. The function is now reusable for files, network sockets, string buffers and whatever you invent next year.

The next chapter takes the same idea further, when the dependency is *behaviour*, not just a destination.

## What you learned

- `std::ostream&` as an injection point; `std::ostringstream` as the test double.
- Pass dependencies in; don't reach out for globals.
- Hard-to-test code usually means tightly coupled code.

## Exercises

1. Add a second parameter: `greet(out, name, greeting)`. Test-drive a default of `"Hello"`.
2. Do the same for input: write `std::string read_name(std::istream&)` and test it with `std::istringstream`.
3. Write `greet` so it works with `std::format` and a template over any stream type. Is the extra complexity worth it over plain `std::ostream&`?
