// A file that only declares the functions must use the external definitions, whatever the link order.
#include "lib.h"
#include <cstdio>
int private_kind(int x);
int private_pointer(int x);
static int shared_kind(int x) { return lib_kind(x) + lib_twice(x) + cxx_kind(x); }
static int shared_pointer(int x) {
  int (*volatile kind)(int) = lib_kind;
  int (*volatile cxx)(int) = &cxx_kind;
  return kind(x) + cxx(x);
}
template <class F> static int call(F f, int x) { return f(x); }
static int shared_deduced(int x) {
  auto kind = lib_kind;
  return kind(x) + call(cxx_kind, x);
}
int private_deduced(int x);
int main() {
  int got[] = {shared_kind(100),  shared_pointer(100),  shared_deduced(100),
               private_kind(100), private_pointer(100), private_deduced(100)};
  int want[] = {326, 222, 222, 313, 211, 211};
  int bad = 0;
  for (int i = 0; i < 6; ++i)
    if (got[i] != want[i]) bad = 1, printf("%d: got %d, want %d\n", i, got[i], want[i]);
  return bad;
}
