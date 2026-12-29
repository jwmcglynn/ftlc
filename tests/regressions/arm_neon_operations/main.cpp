extern "C" int c_operations(void);
#if defined(__aarch64__)
#include "operations.h"
#else
static int operations() { return 0; }
#endif
#include <stdio.h>

int main() {
    int c = c_operations(), cxx = operations();
    if (c || cxx) printf("first wrong operation: %d in C, %d in C++\n", c, cxx);
    return c || cxx;
}
