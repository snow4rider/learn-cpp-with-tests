# 05 · Shapes: interfaces and parameterized tests

Your work: `exercises/ch05_shapes/` · Answer key: `code/ch05_shapes/`

Go has interfaces that types satisfy implicitly. C++ does it with **abstract base classes** and `virtual` functions. We'll write a `Shape` hierarchy and meet **parameterized tests**, which are the C++ answer to Go's table-driven tests.

## Start with one shape

```cpp
TEST(Shapes, SquareRectanglePerimeter) {
  EXPECT_DOUBLE_EQ(Rectangle(10.0, 10.0).perimeter(), 40.0);
}
```

```cpp
class Rectangle {
 public:
  Rectangle(double width, double height);
  double perimeter() const;
  ...
```

Red (compile error, then stub returning 0, then `Which is: 0` vs `40`), then `2.0 * (width_ + height_)`. Green.

`EXPECT_DOUBLE_EQ` compares floating-point values to within a few ULPs. **Never** compare floats with `EXPECT_EQ`; `0.1 + 0.2 != 0.3` will ruin your afternoon.

## The interface

We want circles and triangles too, and code that works with *any* shape. Extract an abstract base:

```cpp
class Shape {
 public:
  virtual ~Shape() = default;
  virtual double area() const = 0;
  virtual double perimeter() const = 0;
};

class Rectangle final : public Shape { ... double area() const override; ... };
```

- `= 0` makes a function **pure virtual**: no implementation, must be overridden.
- `override` makes the compiler check you really are overriding. If you mistype the signature, you get an error instead of a silent new function.
- `final` says nobody derives from `Rectangle` any further.
- **`virtual ~Shape() = default;` is not optional.** Without it, deleting a `Rectangle` through a `Shape*` is undefined behaviour. (Our tests use `make_shared`, which remembers the concrete type and so *hides* this bug. With `std::unique_ptr<Shape>` holding a `Rectangle` it bites, and the compiler may not warn you.)

## Table-driven → parameterized

The Go book uses a slice of structs and loops. GoogleTest has `TEST_P`:

```cpp
struct ShapeCase {
  std::string name;
  std::shared_ptr<Shape> shape;
  double expected_area;
  double expected_perimeter;
};

class ShapeTest : public ::testing::TestWithParam<ShapeCase> {};

TEST_P(ShapeTest, ComputesArea) {
  const auto& c = GetParam();
  EXPECT_NEAR(c.shape->area(), c.expected_area, 1e-9);
}

INSTANTIATE_TEST_SUITE_P(
    AllShapes, ShapeTest,
    ::testing::Values(
        ShapeCase{"rectangle", std::make_shared<Rectangle>(12.0, 6.0), 72.0, 36.0},
        ShapeCase{"circle", std::make_shared<Circle>(10.0),
                  314.1592653589793, 62.83185307179586},
        ShapeCase{"triangle", std::make_shared<Triangle>(3.0, 4.0, 5.0), 6.0, 12.0},
        ShapeCase{"isosceles", std::make_shared<Triangle>(5.0, 5.0, 6.0), 12.0, 16.0}),
    [](const ::testing::TestParamInfo<ShapeCase>& info) { return info.param.name; });
```

Each row becomes its own test in the output. Add a new shape by adding one row, and when a case fails, its name tells you which:

```
AllShapes/ShapeTest.ComputesArea/circle
```

The lambda in the fourth argument is the *name generator*: it turns each row into that readable test name instead of `ComputesArea/1`. (The little `PrintTo` function in the test file is a separate thing: it makes a failure message print `circle` instead of a hex dump of bytes.)

Why `shared_ptr`? `INSTANTIATE_TEST_SUITE_P` copies parameters, and an abstract `Shape` can't be copied by value, so we hold shapes by pointer. The circle's expected values are written out as plain numbers (100π and 20π), so a typo in the implementation's `pi` can't hide in the test too.

## Doing the geometry: red, green, repeat

Add the circle row first. Red (no `Circle` yet). Green:

```cpp
constexpr double pi = 3.14159265358979323846;

double Circle::area() const { return pi * radius_ * radius_; }
```

C++17 has no standard pi: `M_PI` is a common extension, not part of the language, and `std::numbers::pi` only arrives in C++20. A `constexpr` constant in `shapes.cpp` does the job.

Then the triangle. Its area uses Heron's formula: with semi-perimeter `s = (a+b+c)/2`, area is `sqrt(s(s-a)(s-b)(s-c))`. A 3-4-5 triangle gives 6, easy to check by hand, so it makes a good *first* case. But use *two* different triangles: 3-4-5 alone is too forgiving (see "Break it on purpose"), so we add a 5-5-6 isosceles triangle whose area, 12, you can also check by hand.

## Your turn

Now write the tests yourself, then the code, without copying from the walkthrough. The build already expects these files in `exercises/ch05_shapes/`: `shapes_test.cpp`, `shapes.hpp`, `shapes.cpp`.

**Behaviour:** Rectangles, circles and triangles (given three sides) that each know their area and perimeter, usable through one common interface.

**Think about:** How do you write the tests once and run them for every shape? And which shapes make a bug *visible*?

**You'll need:** A base class with a virtual destructor, parameterized tests (`TEST_P`, `INSTANTIATE_TEST_SUITE_P`) and `EXPECT_NEAR` for floating point. Stuck on one of these? Look back at that part of the walkthrough, then write your own tests.

Choose your own function and class names: the chapter shows mine, so your tests will differ from mine, and that is fine. Red, green, refactor. Peek at the answer key last.

## Break it on purpose

Tests are only meaningful if they *can fail*. Once everything is green, sabotage your own implementation in each way below, **one at a time**, and run the tests. Every sabotage should turn at least one test red. If one stays green, you have found a hole: write the test that catches it, then undo the sabotage.

- Don't square the radius in the circle's area.
- Make a rectangle's perimeter use width times height.
- Leave one side out of the triangle's perimeter.
- Drop one factor from Heron's formula by replacing `s - c` with `1`, where `c` is the longest side. With a 3-4-5 triangle as your only triangle it survives. Why? What second triangle fixes it?

One more check: Do your test shapes have different areas and perimeters, so swapping them would be noticed?

## What you learned

- `virtual`, `override`, `final`, and pure virtual functions.
- Always give a polymorphic base a `virtual` destructor.
- `TEST_P` + `INSTANTIATE_TEST_SUITE_P` for table-driven tests.
- `EXPECT_NEAR` / `EXPECT_DOUBLE_EQ` for floating point.

## Exercises

1. Add a `Square` that is just a `Rectangle` with one side. Does a new class even earn its keep?
2. Write a test that checks `Triangle(1, 1, 10)` (impossible) — what does Heron's formula give? Decide what *should* happen and make the test say so.
3. Replace inheritance with a `std::variant<Rectangle, Circle, Triangle>` and `std::visit`. Which is easier to extend with a new shape? With a new operation?
