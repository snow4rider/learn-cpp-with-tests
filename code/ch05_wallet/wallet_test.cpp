#include "wallet.hpp"

#include <gtest/gtest.h>

TEST(Wallet, DepositIncreasesBalance) {
  Wallet wallet;
  wallet.deposit(Bitcoin{10});
  EXPECT_EQ(wallet.balance().value, 10);
}

TEST(Wallet, DepositsAccumulate) {
  Wallet wallet;
  wallet.deposit(Bitcoin{10});
  wallet.deposit(Bitcoin{5});
  EXPECT_EQ(wallet.balance().value, 15);
}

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
