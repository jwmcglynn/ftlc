#if defined(__aarch64__)
#include "check.h"
#include <cmath>

int cmath_after() { return sum(vdupq_n_f32(2)) == 8 ? 0 : 1; }
#else
int cmath_after() { return 0; }
#endif
