#include "wallet.hpp"

void Wallet::deposit(Bitcoin amount) { balance_.value += amount.value; }

Bitcoin Wallet::balance() const { return balance_; }

std::expected<void, WalletError> Wallet::withdraw(Bitcoin amount) {
  if (amount.value > balance_.value) {
    return std::unexpected(WalletError::InsufficientFunds);
  }
  balance_.value -= amount.value;
  return {};
}
