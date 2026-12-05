#include "sum.hpp"

#include <numeric>

int sum(std::span<const int> numbers) {
  return std::accumulate(numbers.begin(), numbers.end(), 0);
}

std::vector<int> sum_all_tails(const std::vector<std::vector<int>>& groups) {
  std::vector<int> totals;
  totals.reserve(groups.size());
  for (const auto& group : groups) {
    totals.push_back(group.empty() ? 0 : sum(std::span<const int>(group).subspan(1)));
  }
  return totals;
}
