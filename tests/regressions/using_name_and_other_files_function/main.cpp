// This file does not include expr.h, so the functions of the same name in outer::inner do not hide these.
#include "matchers.h"
using matchers::Near;
using matchers::Same;
namespace outer::inner {
int UseOwn();
namespace {
auto Wrapped(int value) { return Same(value) + Near(value); }
}  // namespace
int Test() { return Wrapped(10) == 23 && Same(5) == 6 && UseOwn() == 1104 ? 0 : 1; }
}  // namespace outer::inner
int main() { return outer::inner::Test(); }
