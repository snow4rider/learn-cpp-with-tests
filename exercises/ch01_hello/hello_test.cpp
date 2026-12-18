#include "hello.hpp"

#include <gtest/gtest.h>

TEST(Hello, SaysHelloWorld)
{
  EXPECT_EQ(hello(), "Hello, World!");
}

TEST(Hello, GreetsAPerson)
{
  EXPECT_EQ(hello("Chris"), "Hello, Chris");
}