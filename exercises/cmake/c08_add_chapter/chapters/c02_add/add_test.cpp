#include "add.hpp"

#include <gtest/gtest.h>

TEST(Add, AddsTwoNumbers) {
  EXPECT_EQ(add(2, 2), 4);
}

TEST(Add, AddsNegativeNumbers) {
  EXPECT_EQ(add(-3, 1), -2);
}
