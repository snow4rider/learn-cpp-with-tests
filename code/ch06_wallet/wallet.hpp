#pragma once

#include <optional>

struct Bitcoin {
  int value;
};

enum class WalletError { InsufficientFunds };

class Wallet {
 public:
  void deposit(Bitcoin amount);
  Bitcoin balance() const;
  // Returns the error, or std::nullopt if the withdrawal succeeded.
  std::optional<WalletError> withdraw(Bitcoin amount);

 private:
  Bitcoin balance_{0};
};
