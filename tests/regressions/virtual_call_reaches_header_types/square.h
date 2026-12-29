#pragma once
#include "late.h"
#include "shape.h"
enum Kind { kPlain, kFancy };
struct Count { int value; };
template <class T>
struct Helper;
template <class R, class... A>
struct Helper<R(A...)> {
  R get(A...);
  R next(A...);
};
template <class R, class... A>
R Helper<R(A...)>::get(A... a) {
  const Kind kind = kFancy;
  return kind == kPlain ? 0 : next(a...);
}
template <class R, class... A>
R Helper<R(A...)>::next(A...) {
  const Count count{4};
  return count.value;
}
template <class T>
T Late<T>::get() {
  const Count count{3};
  return count.value + kFancy;
}
struct Square : Shape {
  Helper<int()> helper;
  Late<int> late;
  int area() override { return helper.get(); }
  int sides() override { return late.get(); }
};
