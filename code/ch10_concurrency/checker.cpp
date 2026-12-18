#include "checker.hpp"

#include <future>
#include <utility>

std::map<std::string, bool> check_websites(const UrlChecker& check,
                                           const std::vector<std::string>& urls) {
  std::vector<std::future<std::pair<std::string, bool>>> pending;
  pending.reserve(urls.size());
  for (const auto& url : urls) {
    pending.push_back(std::async(std::launch::async, [&check, url] {
      return std::pair<std::string, bool>{url, check(url)};
    }));
  }

  // Only this thread touches the map: no locks needed.
  std::map<std::string, bool> results;
  for (auto& f : pending) {
    results.insert(f.get());
  }
  return results;
}
