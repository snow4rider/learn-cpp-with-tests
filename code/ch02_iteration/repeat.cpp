#include "repeat.hpp"

#include <stdexcept>

std::string repeat(std::string_view text, int count) {
  if (count < 0) {
    throw std::invalid_argument("repeat: count must not be negative");
  }
  std::string result;
  result.reserve(text.size() * static_cast<std::size_t>(count));
  for (int i = 0; i < count; ++i) {
    result.append(text);
  }
  return result;
}
