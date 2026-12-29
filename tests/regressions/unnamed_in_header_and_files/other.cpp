#include "part.h"
namespace w {
namespace {
struct Local {
  long a = 20, b = 30;
};
int counter = 5;
const char* const label = "other";
int same(int n) { return n + 100; }
int used_before(int);
int value(const Local& l) { return int(l.a + l.b); }
namespace deep {
int own(int n) { return n + 1000000; }
}
template <class T> T scaled(T t) { return t * 2; }
}
int other() { return ++counter + same(1) + used_before(1) + value(Local{}) + scaled(3) + in_header() + label[0] + deep::d() + deep::own(0); }
namespace {
int used_before(int n) { return n + 1000; }
}
}
