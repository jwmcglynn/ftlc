#pragma once
namespace matchers {
template <class T>
int Same(T value) { return int(value) + 1; }
int Near(int value);
}  // namespace matchers
