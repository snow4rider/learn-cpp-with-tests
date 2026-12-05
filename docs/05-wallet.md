# 05 · Wallet: references, const, and `std::expected`

Your work: `exercises/ch05_wallet/` · Answer key: `code/ch05_wallet/` (needs **C++23**)

> **Your turn.** Before you read on, write the tests yourself, then the code. The build already expects these files in `exercises/ch05_wallet/`: `wallet_test.cpp`, `wallet.hpp`, `wallet.cpp`.
>
> **Behaviour:** A wallet that holds an amount of a bitcoin-like type, accepts deposits, and allows withdrawals. A withdrawal bigger than the balance must be refused and must leave the balance alone. (Needs C++23.)
>
> **Think about:** What does the wallet look like *after* a failed withdrawal?
>
> **You'll need:** `std::expected` (C++23), `ASSERT_TRUE(result.has_value())` and `result.error()`. New to one of these? Skim that part of the walkthrough, then come back and write your own tests.
>
> Choose your own function and class names: the chapter shows mine, so your tests will differ from mine, and that is fine. Red, green, refactor. Peek at the answer key last.

This chapter covers three things Go people trip over: C++ **copies by default**, `const` is a promise the compiler enforces, and errors have more than one idiom.

> If your toolchain has no `std::expected`, this chapter's CMake detects that and skips it, and the rest of the book still builds. GCC 13+ works. Clang needs libc++ or a newer libstdc++ (Clang 18 on libstdc++ 13 does not expose it; we checked).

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

  const auto result = wallet.withdraw(Bitcoin{10});

  ASSERT_TRUE(result.has_value());
  EXPECT_EQ(wallet.balance().value, 10);
}

TEST(Wallet, OverdraftFailsAndLeavesBalanceAlone) {
  Wallet wallet;
  wallet.deposit(Bitcoin{20});

  const auto result = wallet.withdraw(Bitcoin{100});

  ASSERT_FALSE(result.has_value());
  EXPECT_EQ(result.error(), WalletError::InsufficientFunds);
  EXPECT_EQ(wallet.balance().value, 20);
}
```

Red: stub `withdraw` so it always succeeds and the overdraft test fails:

```
[ RUN      ] Wallet.OverdraftFailsAndLeavesBalanceAlone
code/ch05_wallet/wallet_test.cpp:27: Failure
Value of: result.has_value()
  Actual: true
Expected: false

[  FAILED  ] Wallet.OverdraftFailsAndLeavesBalanceAlone (0 ms)
```

Go returns `(value, error)`. C++ gives you choices:

| idiom | good for |
|-------|----------|
| exceptions | truly exceptional failures, deep call stacks |
| `bool` / error code | tiny APIs, C interop |
| `std::expected<T, E>` (C++23) | *expected* failures the caller must handle |

An overdraft is an ordinary business outcome, not an exceptional event, so `std::expected<void, WalletError>` fits. It either holds "success, no value" or a `WalletError`:

```cpp
enum class WalletError { InsufficientFunds };

std::expected<void, WalletError> Wallet::withdraw(Bitcoin amount) {
  if (amount.value > balance_.value) {
    return std::unexpected(WalletError::InsufficientFunds);
  }
  balance_.value -= amount.value;
  return {};
}
```

Notice the second test also checks the balance **didn't change**. Failure paths are where state gets corrupted, so test the aftermath.

`enum class` (scoped enum) keeps names out of the global scope and refuses silent conversion to `int`.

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
- `std::expected<T, E>` for recoverable, expected failures; exceptions for the exceptional.
- Test the *state after* a failure, not just that it failed.

## Exercises

1. Make `withdraw` reject negative amounts with a second `WalletError`. Test first.
2. Rewrite `withdraw` to throw an exception instead (`class InsufficientFunds : public std::runtime_error`). Rewrite the tests with `EXPECT_THROW`. Which version reads better at the call site?
3. Give `Bitcoin` an `operator==` (a defaulted `operator<=>` works too) so tests can compare whole `Bitcoin`s, then add a `PrintTo` so a failing comparison prints `10 BTC` instead of raw bytes.
