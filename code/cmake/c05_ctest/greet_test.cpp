#include "greet.hpp"

#include <iostream>

// Usage: greet_test <name> <expected>. Exit code 0 is a pass, anything else a failure.
int main(int argc, char* argv[]) {
  if (argc != 3) {
    std::cerr << "usage: greet_test <name> <expected>\n";
    return 2;
  }
  const std::string got = greet(argv[1]);
  if (got != argv[2]) {
    std::cerr << "expected \"" << argv[2] << "\", got \"" << got << "\"\n";
    return 1;
  }
  return 0;
}
