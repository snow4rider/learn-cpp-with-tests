#include "shapes.hpp"

#include <cmath>

namespace {
constexpr double pi = 3.14159265358979323846;
}  // namespace

double Rectangle::area() const { return width_ * height_; }
double Rectangle::perimeter() const { return 2.0 * (width_ + height_); }

double Circle::area() const { return pi * radius_ * radius_; }
double Circle::perimeter() const { return 2.0 * pi * radius_; }

double Triangle::perimeter() const { return a_ + b_ + c_; }
double Triangle::area() const {
  const double s = perimeter() / 2.0;
  return std::sqrt(s * (s - a_) * (s - b_) * (s - c_));
}
