#include "checker.hpp"

#include <gtest/gtest.h>

#include <chrono>
#include <string>
#include <thread>
#include <vector>

using namespace std::chrono_literals;

namespace {

bool fake_checker(const std::string& url) { return url != "waat://furhurterwe.geds"; }

}  // namespace

TEST(CheckWebsites, ReportsEachUrl) {
  const std::vector<std::string> urls{"http://google.com", "http://blog.gypsydave5.com",
                                      "waat://furhurterwe.geds"};

  const auto results = check_websites(fake_checker, urls);

  ASSERT_EQ(results.size(), 3u);
  EXPECT_TRUE(results.at("http://google.com"));
  EXPECT_TRUE(results.at("http://blog.gypsydave5.com"));
  EXPECT_FALSE(results.at("waat://furhurterwe.geds"));
}

TEST(CheckWebsites, ChecksInParallel) {
  std::vector<std::string> urls;
  for (int i = 0; i < 100; ++i) urls.push_back("http://example.com/" + std::to_string(i));

  const auto slow_checker = [](const std::string&) {
    std::this_thread::sleep_for(20ms);
    return true;
  };

  const auto start = std::chrono::steady_clock::now();
  const auto results = check_websites(slow_checker, urls);
  const auto elapsed = std::chrono::steady_clock::now() - start;

  EXPECT_EQ(results.size(), 100u);
  EXPECT_LT(elapsed, 1s);  // serial would take ~2 s
}
