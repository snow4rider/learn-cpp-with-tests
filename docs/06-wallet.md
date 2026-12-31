# 06 · Wallet: references, const, and errors as values

Your work: `exercises/ch06_wallet/` · Answer key: `code/ch06_wallet/`

This chapter covers three things Go people trip over: C++ **copies by default**, `const` is a promise the compiler enforces, and errors have more than one idiom.

## A wallet that deposits

```cpp
struct Bitcoin {
  int value;
};

TEST(Wallet, DepositIncreasesBalance) {
  Wallet wallet;
  wallet.deposit(Bitcoin{10});
  EXPECT_EQ(wallet.balance().value, 10);
}
```

We wrap the number in a `Bitcoin` struct so you can't pass a bare `int` (or a `Dollar`) by accident: a strong type for free, no overhead.

Red, then:

```cpp
class Wallet {
 public:
  void deposit(Bitcoin amount) { balance_.value += amount.value; }
  Bitcoin balance() const { return balance_; }

 private:
  Bitcoin balance_{0};
};
```

A second test deposits twice, to prove deposits *accumulate*:

```cpp
TEST(Wallet, DepositsAccumulate) {
  Wallet wallet;
  wallet.deposit(Bitcoin{10});
  wallet.deposit(Bitcoin{5});
  EXPECT_EQ(wallet.balance().value, 15);
}
```

We only thought of it when we sabotaged our own code at the end of the chapter: with a single deposit per test, "overwrite instead of add" slipped through.

## Copies, references, and why `const`

`Bitcoin` is passed by value: it's one `int`, so a copy is as cheap as anything. For something big you would write `const Bitcoin&` ("look but don't touch, and don't copy"). In Go, `func (w Wallet) Deposit` silently deposits into a *copy*. In C++ the equivalent trap is forgetting that `Wallet w2 = w1;` copies the whole object.

The trailing `const` in `Bitcoin balance() const` promises that calling it won't change the wallet. Try modifying a member inside it: compile error. That's the compiler checking your promise. Mark everything `const` that can be.

## Withdraw, and what to do when it fails

```cpp
TEST(Wallet, WithdrawDecreasesBalance) {
  Wallet wallet;
  wallet.deposit(Bitcoin{20});

  const auto error = wallet.withdraw(Bitcoin{10});

  EXPECT_FALSE(error.has_value());
  EXPECT_EQ(wallet.balance().value, 10);
}

TEST(Wallet, OverdraftFailsAndLeavesBalanceAlone) {
  Wallet wallet;
  wallet.deposit(Bitcoin{20});

  const auto error = wallet.withdraw(Bitcoin{100});

  EXPECT_EQ(error, WalletError::InsufficientFunds);
  EXPECT_EQ(wallet.balance().value, 20);
}
```

Red: stub `withdraw` so it always succeeds and the overdraft test fails:

```
[ RUN      ] Wallet.OverdraftFailsAndLeavesBalanceAlone
code/ch06_wallet/wallet_test.cpp:34: Failure
Expected equality of these values:
  error
    Which is: (nullopt)
  WalletError::InsufficientFunds
    Which is: 4-byte object <00-00 00-00>

[  FAILED  ] Wallet.OverdraftFailsAndLeavesBalanceAlone (0 ms)
```

Go returns `(value, error)`. C++ gives you choices:

| idiom | good for |
|-------|----------|
| exceptions | truly exceptional failures, deep call stacks |
| `bool` / error code | tiny APIs, C interop |
| `std::optional<Error>` | *expected* failures of an operation that returns nothing else |

An overdraft is an ordinary business outcome, not an exceptional event, so we return a `std::optional<WalletError>`: either a `WalletError`, or `std::nullopt` for "nothing went wrong". It reads like Go's `err`, with `std::nullopt` playing `nil`:

```cpp
enum class WalletError { InsufficientFunds };

std::optional<WalletError> Wallet::withdraw(Bitcoin amount) {
  if (amount.value > balance_.value) {
    return WalletError::InsufficientFunds;
  }
  balance_.value -= amount.value;
  return std::nullopt;
}
```

At the call site, C++17's `if` with an initializer even looks like Go's `if err := ...; err != nil`:

```cpp
if (const auto error = wallet.withdraw(Bitcoin{100}); error.has_value()) {
  // handle *error
}
```

Mind the direction: a *full* optional means *failure* here. That's why the tests call the variable `error`, not `result`. (C++23 adds `std::expected<T, E>`, which holds either a value or an error, for functions that need to return both kinds.)

Notice the second test also checks the balance **didn't change**. Failure paths are where state gets corrupted, so test the aftermath.

`enum class` (scoped enum) keeps names out of the global scope and refuses silent conversion to `int`.

## Your turn

Now write the tests yourself, then the code, without copying from the walkthrough. The build already expects these files in `exercises/ch06_wallet/`: `wallet_test.cpp`, `wallet.hpp`, `wallet.cpp`.

**Behaviour:** A wallet that holds an amount of a bitcoin-like type, accepts deposits, and allows withdrawals. A withdrawal bigger than the balance must be refused and must leave the balance alone.

**Think about:** What does the wallet look like *after* a failed withdrawal?

**You'll need:** `std::optional` (a value or nothing: `has_value()`, `std::nullopt`) and `enum class`. Stuck on one of these? Look back at that part of the walkthrough, then write your own tests.

Choose your own function and class names: the chapter shows mine, so your tests will differ from mine, and that is fine. Red, green, refactor. Peek at the answer key last.

## Break it on purpose

Tests are only meaningful if they *can fail*. Once everything is green, sabotage your own implementation in each way below, **one at a time**, and run the tests. Every sabotage should turn at least one test red. If one stays green, you have found a hole: write the test that catches it, then undo the sabotage.

- Let withdraw succeed even when the balance is too small.
- Make withdraw forget to subtract.
- Make a refused withdraw still subtract from the balance.
- Make deposit overwrite the balance instead of adding to it. Did you ever deposit twice in one test?

One more check: After a failed withdrawal, did you check the *state* of the wallet and not only the error?

## What you learned

- C++ copies by default; use `const T&` for big things you only read.
- `const` member functions are a checked promise.
- Return an error as a value (`std::optional<Error>`) for recoverable, expected failures; exceptions for the exceptional.
- Test the *state after* a failure, not just that it failed.

## Exercises

1. Make `withdraw` reject negative amounts with a second `WalletError`. Test first.
2. Rewrite `withdraw` to throw an exception instead (`class InsufficientFunds : public std::runtime_error`). Rewrite the tests with `EXPECT_THROW`. Which version reads better at the call site?
3. Give `Bitcoin` an `operator==` so tests can compare whole `Bitcoin`s, then add a `PrintTo` so a failing comparison prints `10 BTC` instead of raw bytes.
