// Files whose unnamed namespaces have the same names, inside a namespace where a header has an unnamed namespace too.
#include "part.h"
namespace w {
int other();
namespace {
struct Local {
  int a = 2;
};
int counter = 50;
const char* const label = "main";
int same(int n) { return n + 200; }
int used_before(int);
int value(const Local& l) { return l.a; }
namespace deep {
int own(int n) { return n + 2000000; }
}
template <class T> T scaled(T t) { return t * 3; }
}
int here() { return ++counter + same(1) + used_before(1) + value(Local{}) + scaled(3) + in_header() + label[0] + deep::d() + deep::own(0); }
namespace {
int used_before(int n) { return n + 2000; }
}
}
int main() {
  if (w::other() != 6 + 101 + 1001 + 50 + 6 + 1 + 'o' + 1000007) return 1;
  if (w::here() != 51 + 201 + 2001 + 2 + 9 + 1 + 'm' + 2000007) return 2;
  return w::header_user() - 1;
}
