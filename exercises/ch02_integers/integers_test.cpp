#include "integers.hpp"

#include <gtest/gtest.h>

TEST(Integers, AddsTwoNumbers)
{
    EXPECT_EQ(add(2, 2), 4);
}

TEST(Integers, AddsNegativeNumbers)
{
    EXPECT_EQ(add(-1, 1), 0);
}