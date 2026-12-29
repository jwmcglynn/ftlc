// Vectors of one size convert to each other without a cast, as they do with Clang on arm64.
#include <arm_neon.h>

static uint8x8_t same(uint8x8_t v) { return v; }
static uint8x8_t returned(int16x4_t v) { return v; }

static int conversions(void) {
    const int8x8_t minus = vdup_n_s8(-1);
    const int16x4_t words = vdup_n_s16(0x0102);
    uint8x8_t v = minus;
    if (vget_lane_u8(v, 7) != 255) return 1;
    v = words;
    if (vget_lane_u8(v, 0) != 2 || vget_lane_u8(v, 1) != 1) return 2;
    if (vget_lane_u8(same(minus), 3) != 255 || vget_lane_u8(returned(words), 6) != 2) return 3;
    if (vget_lane_u8(vadd_u8(minus, words), 1) != 0) return 4;
    uint8x8x2_t pair = {{minus, words}};
    uint8x8_t list[2] = {words, minus};
    pair.val[0] = vadd_u8(pair.val[0], list[1]);
    if (vget_lane_u8(pair.val[0], 5) != 254 || vget_lane_u8(pair.val[1], 5) != 1) return 5;
    v = vtbl1_u8(vget_low_u8(vdupq_n_u8(9)), v);
    if (vget_lane_u8(v, 0) != 9) return 6;
    v = vget_lane_u8(v, 0) == 9 ? v : minus;
    float32x4_t ones = vreinterpretq_f32_u32(vdupq_n_u32(0x3F800000));
    uint32x4_t bits = ones;
    return vgetq_lane_u32(bits, 2) == 0x3F800000 && vget_lane_u8(v, 1) == 9 ? 0 : 7;
}
