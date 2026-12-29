/* The vectors of a C file next to those of arm_neon.h, in a program that has C++ files too. */
typedef unsigned short words __attribute__((vector_size(16)));
#if defined(__aarch64__)
#include "conversions.h"
int second(void) {
    words w = vdupq_n_u16(3);
    uint16x8_t v = w + w;
    return vgetq_lane_u16(v, 7) == 6 ? conversions() : 8;
}
#else
int second(void) {
    words w = {1, 2};
    return (w + w)[1] == 4 ? 0 : 8;
}
#endif
