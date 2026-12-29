#if defined(__aarch64__)
#include <stdfloat>
#include <math.h>
#include <cmath>
#include "check.h"

static_assert(same<std::float32_t, _Float32> && !same<std::float32_t, float> && !same<std::float64_t, double>);
static int which(std::float32_t) { return 1; }
static int which(float32_t) { return 2; }
int all_before() { return sum(vdupq_n_f32(2)) == 8 && which(std::float32_t(1)) == 1 && which(float32_t(1)) == 2 ? 0 : 1; }
#else
int all_before() { return 0; }
#endif
