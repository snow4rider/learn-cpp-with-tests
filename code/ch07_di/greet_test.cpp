#include "greet.hpp"

#include <gtest/gtest.h>

#include <sstream>

TEST(Greet, WritesAGreetingToAnyStream) {
  std::ostringstream out;
  greet(out, "Chris");
  EXPECT_EQ(out.str(), "Hello, Chris");
}
