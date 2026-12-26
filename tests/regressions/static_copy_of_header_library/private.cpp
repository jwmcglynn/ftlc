// This file has its own private copy, built with other options.
#define LIB_IMPLEMENTATION
#define LIB_STATIC
#define LIB_SMALL
#include "lib.h"
int private_kind(int x) { return lib_kind(x) + lib_twice(x) + cxx_kind(x); }
int private_pointer(int x) {
  int (*volatile kind)(int) = lib_kind;
  int (*volatile cxx)(int) = &cxx_kind;
  return kind(x) + cxx(x);
}
template <class F> static int call(F f, int x) { return f(x); }
int private_deduced(int x) {
  auto kind = lib_kind;
  return kind(x) + call(cxx_kind, x);
}
