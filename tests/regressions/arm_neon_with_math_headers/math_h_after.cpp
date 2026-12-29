#if defined(__aarch64__)
#include "check.h"
#include <math.h>

int math_h_after() { return sum(vdupq_n_f32(2)) == 8 ? 0 : 1; }
#else
int math_h_after() { return 0; }
#endif
