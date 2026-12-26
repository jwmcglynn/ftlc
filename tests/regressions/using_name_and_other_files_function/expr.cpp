#include "expr.h"
namespace outer::inner {
int Same(const int& a, const int& b, const char*) { return a * 100 + b; }
int Near(int a, int b) { return a * 1000 + b; }
int UseOwn() { return Same(1, 2) + Near(1, 2); }
}  // namespace outer::inner
