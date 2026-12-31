#include "wallet.hpp"

void Wallet::deposit(Bitcoin amount) { balance_.value += amount.value; }

Bitcoin Wallet::balance() const { return balance_; }

std::optional<WalletError> Wallet::withdraw(Bitcoin amount) {
  if (amount.value > balance_.value) {
    return WalletError::InsufficientFunds;
  }
  balance_.value -= amount.value;
  return std::nullopt;
}
