# 05 · Wallet: references, const, and `std::expected`

Code: `code/ch05_wallet/` (needs **C++23**)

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

## What you learned

- C++ copies by default; use `const T&` for big things you only read.
- `const` member functions are a checked promise.
- `std::expected<T, E>` for recoverable, expected failures; exceptions for the exceptional.
- Test the *state after* a failure, not just that it failed.

## Exercises

1. Make `withdraw` reject negative amounts with a second `WalletError`. Test first.
2. Rewrite `withdraw` to throw an exception instead (`class InsufficientFunds : public std::runtime_error`). Rewrite the tests with `EXPECT_THROW`. Which version reads better at the call site?
3. Give `Bitcoin` an `operator==` (a defaulted `operator<=>` works too) so tests can compare whole `Bitcoin`s, then add a `PrintTo` so a failing comparison prints `10 BTC` instead of raw bytes.
