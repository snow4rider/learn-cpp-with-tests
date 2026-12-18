#include "greet.hpp"

void greet(std::ostream& out, std::string_view name) {
  out << "Hello, " << name;
}
