// Vector variables that some path leaves undefined, more of them than there are registers.
#if defined(__aarch64__)
#include <arm_neon.h>

__attribute__((noinline)) static void halves(const uint32x4_t* p, uint16_t* o) {
    uint16x8_t r[2], g[2], b[2], a[2];
    const uint32x4_t one = vdupq_n_u32(1), two = vdupq_n_u32(2), three = vdupq_n_u32(3), four = vdupq_n_u32(4),
                     five = vdupq_n_u32(5), six = vdupq_n_u32(6), seven = vdupq_n_u32(7), eight = vdupq_n_u32(8);
    for (int n = 0; n < 4; ++n) {
        uint32x4_t v = vaddq_u32(p[n], one);
        uint32x4_t w = vmulq_u32(v, two), x = vmulq_u32(v, three), y = vmulq_u32(v, four);
        v = vsubq_u32(vaddq_u32(vaddq_u32(v, five), six), vaddq_u32(vaddq_u32(three, eight), one));
        w = vsubq_u32(vaddq_u32(w, seven), vsubq_u32(eight, one));
        const uint16x4_t rn = vmovn_u32(v), gn = vmovn_u32(w), bn = vmovn_u32(x), an = vmovn_u32(y);
        if (n == 0) {
            r[0] = vcombine_u16(rn, vdup_n_u16(0)), g[0] = vcombine_u16(gn, vdup_n_u16(0));
            b[0] = vcombine_u16(bn, vdup_n_u16(0)), a[0] = vcombine_u16(an, vdup_n_u16(0));
        } else if (n == 1) {
            r[0] = vcombine_u16(vget_low_u16(r[0]), rn), g[0] = vcombine_u16(vget_low_u16(g[0]), gn);
            b[0] = vcombine_u16(vget_low_u16(b[0]), bn), a[0] = vcombine_u16(vget_low_u16(a[0]), an);
        } else if (n == 2) {
            r[1] = vcombine_u16(rn, vdup_n_u16(0)), g[1] = vcombine_u16(gn, vdup_n_u16(0));
            b[1] = vcombine_u16(bn, vdup_n_u16(0)), a[1] = vcombine_u16(an, vdup_n_u16(0));
        } else {
            r[1] = vcombine_u16(vget_low_u16(r[1]), rn), g[1] = vcombine_u16(vget_low_u16(g[1]), gn);
            b[1] = vcombine_u16(vget_low_u16(b[1]), bn), a[1] = vcombine_u16(vget_low_u16(a[1]), an);
        }
    }
    vst1q_u16(o, r[0]), vst1q_u16(o + 8, r[1]), vst1q_u16(o + 16, g[0]), vst1q_u16(o + 24, g[1]);
    vst1q_u16(o + 32, b[0]), vst1q_u16(o + 40, b[1]), vst1q_u16(o + 48, a[0]), vst1q_u16(o + 56, a[1]);
}

int main() {
    uint32x4_t p[4];
    for (unsigned n = 0; n < 4; ++n) p[n] = uint32x4_t{4 * n, 4 * n + 1, 4 * n + 2, 4 * n + 3};
    uint16_t o[64];
    halves(p, o);
    for (unsigned n = 0; n < 16; ++n)
        if (o[n] != n || o[16 + n] != 2 * (n + 1) || o[32 + n] != 3 * (n + 1) || o[48 + n] != 4 * (n + 1)) return 1;
    return 0;
}
#else
int main() { return 0; }
#endif
