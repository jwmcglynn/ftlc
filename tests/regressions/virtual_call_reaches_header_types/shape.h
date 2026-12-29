#pragma once
struct Shape {
  virtual ~Shape() = default;
  virtual int area() = 0;
  virtual int sides() = 0;
};
Shape* make();
