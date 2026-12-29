// A source file defines what a header only declares in an unnamed namespace, and uses both directly.
#include "part.h"
namespace w {
namespace {
int f() { return 1; }
int f(int n) { return 10 * n; }
struct Later {
  int v;
};
int read(const Later& l) { return l.v; }
template <class T, class U> T twice(T t) { return t * 2; }
namespace deep {
int d() { return 300; }
}
}
int direct() { return f() + f(1) + read(Later{4}) + twice(5) + thrice(1); }
}
namespace {
int top() { return 1000; }
}
int main() { return w::g() + h() + w::direct() - 1349; }
