#if defined(__aarch64__)
#include <math.h>
#include <arm_neon.h>

_Static_assert(_Generic((float32_t)0, float: 1, default: 0) && _Generic((float64_t)0, double: 1, default: 0), "");

int main(void) {
    float32_t in[4] = {1, 2, 3, 4};
    float64_t sum = vaddvq_f32(vld1q_f32(in));
    return sum == 10 && floor(sum) == 10 ? 0 : 1;
}
#else
int main(void) { return 0; }
#endif
