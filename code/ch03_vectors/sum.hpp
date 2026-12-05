#pragma once

#include <span>
#include <vector>

int sum(std::span<const int> numbers);

// For each inner vector, sums everything except its first element (empty -> 0).
std::vector<int> sum_all_tails(const std::vector<std::vector<int>>& groups);
