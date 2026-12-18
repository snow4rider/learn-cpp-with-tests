#include "countdown.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <sstream>
#include <string>
#include <vector>

namespace {

using ::testing::StrictMock;

class MockSleeper : public Sleeper {
 public:
  MOCK_METHOD(void, sleep, (), (override));
};

// Records writes and sleeps in one shared log so we can check their order.
class SpyAll : public Sleeper {
 public:
  void sleep() override { log.push_back("sleep"); }
  std::vector<std::string> log;
};

class LoggingBuf : public std::stringbuf {
 public:
  explicit LoggingBuf(std::vector<std::string>& log) : log_(log) {}

 protected:
  int sync() override {
    log_.push_back("write");
    return std::stringbuf::sync();
  }

 private:
  std::vector<std::string>& log_;
};

}  // namespace

TEST(Countdown, PrintsThreeTwoOneGo) {
  std::ostringstream out;
  StrictMock<MockSleeper> sleeper;
  EXPECT_CALL(sleeper, sleep()).Times(3);

  countdown(out, sleeper);

  EXPECT_EQ(out.str(), "3\n2\n1\nGo!\n");
}

TEST(Countdown, SleepsBetweenWritesInOrder) {
  SpyAll spy;
  LoggingBuf buf(spy.log);
  std::ostream out(&buf);

  countdown(out, spy);

  const std::vector<std::string> expected{"write", "sleep", "write", "sleep",
                                          "write", "sleep", "write"};
  EXPECT_EQ(spy.log, expected);
}
