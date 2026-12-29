#if defined(__aarch64__)
#include <cmath>
#include "check.h"

int cmath_before() { return sum(vdupq_n_f32(2)) == 8 ? 0 : 1; }
#else
int cmath_before() { return 0; }
#endif
