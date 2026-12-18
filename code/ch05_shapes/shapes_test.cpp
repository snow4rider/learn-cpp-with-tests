#include "shapes.hpp"

#include <gtest/gtest.h>

#include <memory>
#include <numbers>
#include <string>

namespace {

struct ShapeCase {
  std::string name;
  std::shared_ptr<Shape> shape;
  double expected_area;
  double expected_perimeter;
};

// Lets gtest print the case name in failure output.
void PrintTo(const ShapeCase& c, std::ostream* os) { *os << c.name; }

class ShapeTest : public ::testing::TestWithParam<ShapeCase> {};

}  // namespace

TEST_P(ShapeTest, ComputesArea) {
  const auto& c = GetParam();
  EXPECT_NEAR(c.shape->area(), c.expected_area, 1e-9);
}

TEST_P(ShapeTest, ComputesPerimeter) {
  const auto& c = GetParam();
  EXPECT_NEAR(c.shape->perimeter(), c.expected_perimeter, 1e-9);
}

INSTANTIATE_TEST_SUITE_P(
    AllShapes, ShapeTest,
    ::testing::Values(
        ShapeCase{"rectangle", std::make_shared<Rectangle>(12.0, 6.0), 72.0, 36.0},
        ShapeCase{"circle", std::make_shared<Circle>(10.0),
                  std::numbers::pi * 100.0, std::numbers::pi * 20.0},
        ShapeCase{"triangle", std::make_shared<Triangle>(3.0, 4.0, 5.0), 6.0, 12.0},
        ShapeCase{"isosceles", std::make_shared<Triangle>(5.0, 5.0, 6.0), 12.0, 16.0}),
    [](const ::testing::TestParamInfo<ShapeCase>& info) { return info.param.name; });

TEST(Shapes, SquareRectanglePerimeter) {
  EXPECT_DOUBLE_EQ(Rectangle(10.0, 10.0).perimeter(), 40.0);
}
