#include "sum.hpp"

#include <iterator>
#include <numeric>

int sum(const std::vector<int>& numbers) {
  return std::accumulate(numbers.begin(), numbers.end(), 0);
}

std::vector<int> sum_all_tails(const std::vector<std::vector<int>>& groups) {
  std::vector<int> totals;
  totals.reserve(groups.size());
  for (const auto& group : groups) {
    totals.push_back(group.empty() ? 0 : std::accumulate(std::next(group.begin()), group.end(), 0));
  }
  return totals;
}
