#include "greet.hpp"

#include <gtest/gtest.h>

TEST(Greet, GreetsTheWorld) {
  EXPECT_EQ(greet("world"), "Hello, world");
}

TEST(Greet, GreetsChris) {
  EXPECT_EQ(greet("Chris"), "Hello, Chris");
}
