#pragma once

#include <string>
#include <string_view>

// Returns `text` repeated `count` times. Throws std::invalid_argument if count < 0.
std::string repeat(std::string_view text, int count);
