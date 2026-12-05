#pragma once

#include <ostream>

struct Sleeper {
  virtual ~Sleeper() = default;
  virtual void sleep() = 0;
};

// Actually waits one second.
struct RealSleeper final : Sleeper {
  void sleep() override;
};

void countdown(std::ostream& out, Sleeper& sleeper);
