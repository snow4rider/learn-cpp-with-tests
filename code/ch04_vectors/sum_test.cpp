#include "sum.hpp"

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include <vector>

using ::testing::ElementsAre;

TEST(Sum, AddsUpAVector) {
  const std::vector<int> numbers{1, 2, 3, 4, 5};
  EXPECT_EQ(sum(numbers), 15);
}

TEST(Sum, EmptyIsZero) {
  EXPECT_EQ(sum({}), 0);
}

TEST(SumAllTails, SumsEverythingButTheFirstElementOfEach) {
  EXPECT_THAT(sum_all_tails({{1, 2}, {0, 9}}), ElementsAre(2, 9));
}

TEST(SumAllTails, EmptyVectorGivesZero) {
  EXPECT_THAT(sum_all_tails({{}, {3, 4, 5}}), ElementsAre(0, 9));
}
