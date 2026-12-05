#include "repeat.hpp"

#include <gtest/gtest.h>

#include <stdexcept>

TEST(Repeat, RepeatsACharacterFiveTimes) {
  EXPECT_EQ(repeat("a", 5), "aaaaa");
}

TEST(Repeat, RepeatsAMultiCharacterString) {
  EXPECT_EQ(repeat("ab", 3), "ababab");
}

TEST(Repeat, ZeroTimesGivesEmptyString) {
  EXPECT_EQ(repeat("x", 0), "");
}

TEST(Repeat, NegativeCountThrows) {
  EXPECT_THROW(repeat("x", -1), std::invalid_argument);
}
