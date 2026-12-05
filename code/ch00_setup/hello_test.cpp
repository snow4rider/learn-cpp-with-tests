#include "hello.hpp"

#include <gtest/gtest.h>

TEST(Hello, SaysHelloWorld) {
  EXPECT_EQ(hello(), "Hello, world");
}
