#if defined(__aarch64__)
#include <math.h>
#include "check.h"

int math_h_before() { return sum(vdupq_n_f32(2)) == 8 ? 0 : 1; }
#else
int math_h_before() { return 0; }
#endif
