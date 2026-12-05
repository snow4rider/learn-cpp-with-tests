# 06 · Maps

Code: `code/ch06_maps/`

C++ has two map types: `std::map` (sorted, tree) and `std::unordered_map` (hash). We'll build a tiny dictionary around `std::unordered_map` and meet `std::optional` and a famous trap.

## Search

```cpp
TEST(Dictionary, SearchFindsAKnownWord) {
  Dictionary dict;
  dict.add("test", "this is just a test");

  const auto found = dict.search("test");

  ASSERT_TRUE(found.has_value());
  EXPECT_EQ(*found, "this is just a test");
}
```

`search` returns `std::optional<std::string>`: either a definition or "nothing". `has_value()` checks, `*found` unwraps. (Unwrapping an empty optional is undefined behaviour, which is why the test uses `ASSERT_` rather than `EXPECT_`: stop before the crash.)

Write a skeletal `add` and `search`, watch it fail, then:

```cpp
std::optional<std::string> Dictionary::search(const std::string& word) const {
  const auto it = entries_.find(word);
  if (it == entries_.end()) return std::nullopt;
  return it->second;
}
```

## The trap: `operator[]`

You might be tempted by `return entries_[word];`. Don't. `operator[]` on a map **inserts a default value if the key is missing**. A lookup that modifies the map! It also won't compile in a `const` method, which is the compiler saving you. Use `find` (or `at`, which throws).

A test pins down the miss case:

```cpp
TEST(Dictionary, SearchMissIsNullopt) {
  Dictionary dict;
  EXPECT_FALSE(dict.search("unknown").has_value());
}
```

## Add, update, remove

Same rhythm each time: failing test, minimal code.

```cpp
TEST(Dictionary, AddingADuplicateThrows) {
  Dictionary dict;
  dict.add("test", "first");
  EXPECT_THROW(dict.add("test", "second"), WordExists);
  EXPECT_EQ(*dict.search("test"), "first");   // the original survived
}
```

Red (if `add` just inserts and never checks):

```
[ RUN      ] Dictionary.AddingADuplicateThrows
code/ch06_maps/dictionary_test.cpp:23: Failure
Expected: dict.add("test", "second") throws an exception of type WordExists.
  Actual: it throws nothing.

[  FAILED  ] Dictionary.AddingADuplicateThrows (0 ms)
```

Green:

```cpp
void Dictionary::add(std::string word, std::string definition) {
  if (!entries_.try_emplace(std::move(word), std::move(definition)).second) {
    throw WordExists();
  }
}
```

`try_emplace` inserts only if the key is absent, and returns a `pair<iterator, bool>`; the `.second` says whether it actually inserted. (You can unpack the pair with a *structured binding*, `auto [it, inserted] = ...`, which reads nicely when you need both parts.)

`update` and `remove` throw `WordNotFound` when the word doesn't exist. `erase(key)` returns how many elements it removed, which makes `remove` a one-liner check:

```cpp
void Dictionary::remove(const std::string& word) {
  if (entries_.erase(word) == 0) throw WordNotFound();
}
```

Our errors are small types derived from `std::runtime_error`, so you can catch them specifically (`catch (const WordExists&)`) or generically.

## Refactor

`update` and `remove` both repeat "look it up, throw if missing". Two copies is not enough to justify extracting a helper; wait for a third. The tests make either choice safe.

## Why exceptions here but `expected` in chapter 05?

Honestly, either would do, and that's the point: pick one idiom per API and stay consistent. Exercise 2 asks you to swap.

## What you learned

- `std::unordered_map` vs `std::map`.
- `find`, `try_emplace`, `erase`; never `operator[]` for lookups.
- `std::optional` for "maybe a value".
- `try_emplace` and its `.second`; structured bindings for unpacking pairs.
- Custom exception types.

## Exercises

1. Swap the exception-based errors for `std::expected<void, DictionaryError>`. Rewrite the tests. Which do you prefer?
2. Try changing `unordered_map` to `std::map`. Do any tests change? (They shouldn't: that's what tests are for.) Add a `words()` method returning keys: what order do you get from each?
3. Add case-insensitive lookup. Where does the complexity belong: in `Dictionary` or in a custom key type?
