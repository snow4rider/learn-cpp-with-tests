#pragma once

#include <expected>

struct Bitcoin {
  int value;
};

enum class WalletError { InsufficientFunds };

class Wallet {
 public:
  void deposit(Bitcoin amount);
  Bitcoin balance() const;
  std::expected<void, WalletError> withdraw(Bitcoin amount);

 private:
  Bitcoin balance_{0};
};
