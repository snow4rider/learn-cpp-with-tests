#include <gtest/gtest.h>

// Nothing to build: if this passes, your compiler, CMake and GoogleTest work.
TEST(Setup, ToolchainWorks) {
  EXPECT_EQ(1 + 1, 2);
}
