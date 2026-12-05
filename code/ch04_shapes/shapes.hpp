#pragma once

class Shape {
 public:
  virtual ~Shape() = default;  // delete through a base pointer safely
  virtual double area() const = 0;
  virtual double perimeter() const = 0;
};

class Rectangle final : public Shape {
 public:
  Rectangle(double width, double height) : width_(width), height_(height) {}
  double area() const override;
  double perimeter() const override;

 private:
  double width_;
  double height_;
};

class Circle final : public Shape {
 public:
  explicit Circle(double radius) : radius_(radius) {}
  double area() const override;
  double perimeter() const override;

 private:
  double radius_;
};

class Triangle final : public Shape {
 public:
  Triangle(double a, double b, double c) : a_(a), b_(b), c_(c) {}
  double area() const override;  // Heron's formula
  double perimeter() const override;

 private:
  double a_;
  double b_;
  double c_;
};
