#include "countdown.hpp"

#include <chrono>
#include <thread>

void RealSleeper::sleep() {
  std::this_thread::sleep_for(std::chrono::seconds(1));
}

void countdown(std::ostream& out, Sleeper& sleeper) {
  for (int i = 3; i > 0; --i) {
    out << i << '\n' << std::flush;  // flush so each number appears *before* we sleep
    sleeper.sleep();
  }
  out << "Go!\n" << std::flush;
}
