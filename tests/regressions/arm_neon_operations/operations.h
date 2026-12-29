// The results of arm_neon.h, as Clang computes them.
#include <arm_neon.h>
#include <math.h>
#include <string.h>

static int differs(const void* p, int size, uint64_t low, uint64_t high) {
    uint64_t v[2] = {0, 0};
    memcpy(v, p, (size_t)size);
    return v[0] != low || v[1] != high;
}
#define CHECK(type, value, low, high) \
    { ++n; type r = value; if (differs(&r, sizeof r, low, high)) return n; }

static uint64_t hash(const void* p, int size) {
    uint64_t h = 7;
    for (int i = 0; i < size; ++i) h = (h ^ ((const uint8_t*)p)[i]) * 1099511628211u;
    return h;
}
#define CHECK_MEMORY(value) { ++n; if (hash(out, sizeof out) != value) return n; memset(out, 0, sizeof out); }

// The number of the first operation with a wrong result, or 0.
static int operations(void) {
    static const int8_t signs[16] = {-128, 127, 0, -1, 1, 100, -100, 64, -64, 5, -7, 33, -33, 90, -2, 126};
    static const uint8_t mixed[16] = {0, 255, 128, 127, 1, 254, 17, 34, 99, 100, 101, 200, 3, 77, 240, 15};
    static const uint8_t index[16] = {0, 15, 16, 31, 32, 63, 64, 255, 7, 8, 1, 128, 47, 48, 5, 240};
    static const int16_t shorts[8] = {-32768, 32767, 0, -1, 255, 256, -129, 12345};
    static const int32_t ints[4] = {-2147483647 - 1, 2147483647, -70000, 32768};
    static const float halves[4] = {2.5f, -3.5f, 0.3f, 1e10f};
    uint8_t bytes[64], out[128] = {0};
    for (int i = 0; i < 64; ++i) bytes[i] = (uint8_t)(i * 37 + 11);
    int8x16_t s8 = vld1q_s8(signs);
    uint8x16_t u8 = vld1q_u8(mixed), idx = vld1q_u8(index);
    int16x8_t s16 = vld1q_s16(shorts);
    int32x4_t s32 = vld1q_s32(ints);
    int64x2_t s64 = vcombine_s64(vcreate_s64(0x8000000000000001u), vcreate_s64(0x7FFFFFFFFFFFFFFFu));
    float special[4] = {-0.0f, INFINITY, NAN, -1.5f}, others[4] = {0.0f, 0.0f, 2.0f, -INFINITY};
    float32x4_t f = vld1q_f32(special), g = vld1q_f32(others), h = vld1q_f32(halves);
    uint8x16x2_t two = {{u8, vreinterpretq_u8_s8(s8)}};
    uint8x16x4_t four = vld1q_u8_x4(bytes);
    uint8x8x2_t small = {{vget_low_u8(u8), vget_high_u8(u8)}};
    int n = 0;
    CHECK(int8x16_t, vqaddq_s8(s8, vdupq_n_s8(100)), 0x7F007F6563647FE4u, 0x7F627F437F5D6924u)
    CHECK(uint8x16_t, vqsubq_u8(u8, vdupq_n_u8(100)), 0x9A001B1C9B00u, 0x8C000064010000u)
    CHECK(int16x8_t, vqaddq_s16(s16, s16), 0xFFFE00007FFF8000u, 0x6072FEFE020001FEu)
    CHECK(int32x4_t, vqsubq_s32(vnegq_s32(s32), s32), 0x8000000000000000u, 0xFFFF0000000222E0u)
    CHECK(int64x2_t, vqaddq_s64(s64, vdupq_n_s64(-2)), 0x8000000000000000u, 0x7FFFFFFFFFFFFFFDu)
    CHECK(uint64x2_t, vqaddq_u64(vreinterpretq_u64_s64(s64), vdupq_n_u64(1)),
          0x8000000000000002u, 0x8000000000000000u)
    CHECK(int8x16_t, vqabsq_s8(s8), 0x4064640101007F7Fu, 0x7E025A2121070540u)
    CHECK(int8x16_t, vabsq_s8(s8), 0x4064640101007F80u, 0x7E025A2121070540u)
    CHECK(int16x8_t, vqnegq_s16(s16), 0x1000080017FFFu, 0xCFC70081FF00FF01u)
    CHECK(uint8x16_t, vabdq_u8(u8, idx), 0xDD2FBF1F6070F000u, 0xE1EB1D2C48645C5Cu)
    CHECK(int16x8_t, vabdl_s8(vget_low_s8(s8), vget_high_s8(s8)), 0x220007007A0040u, 0x3E0062000A0022u)
    CHECK(uint8x16_t, vhaddq_u8(u8, idx), 0x90289E104F488700u, 0x7F7A3E19A4333635u)
    CHECK(uint8x16_t, vrhaddq_u8(u8, idx), 0x91299F114F488700u, 0x807B3F19A4333635u)
    CHECK(int8x16_t, vhsubq_s8(s8, vreinterpretq_s8_u8(idx)), 0x20AE12F0F0F838C0u, 0x47FC15D850FCFEDCu)
    CHECK(int16x8_t, vqdmulhq_s16(s16, s16), 0x7FFE7FFF, 0x122A000000020001u)
    CHECK(int16x8_t, vqrdmulhq_s16(s16, vdupq_n_s16(-32768)), 0x1000080017FFFu, 0xCFC70081FF00FF01u)
    CHECK(int32x4_t, vqdmull_s16(vget_low_s16(s16), vget_low_s16(s16)), 0x7FFE00027FFFFFFFu, 0x200000000u)
    CHECK(int32x4_t, vqdmlal_s16(s32, vget_low_s16(s16), vget_high_s16(s16)), 0x7FFFFFFF80000000u, 0x1F8EFFFEEE90u)
    CHECK(int32x4_t, vqrdmulhq_lane_s32(s32, vget_low_s32(s32), 1), 0x7FFFFFFE80000001u, 0x8000FFFEEE90u)
    CHECK(uint8x8_t, vqmovn_u16(vreinterpretq_u16_s16(s16)), 0xFFFFFFFFFF00FFFFu, 0x0)
    CHECK(uint8x8_t, vqmovun_s16(s16), 0xFF00FFFF0000FF00u, 0x0)
    CHECK(int8x8_t, vqmovn_s16(s16), 0x7F807F7FFF007F80u, 0x0)
    CHECK(int32x2_t, vqmovn_s64(s64), 0x7FFFFFFF80000000u, 0x0)
    CHECK(uint8x16_t, vqmovun_high_s16(vget_low_u8(u8), s16), 0x2211FE017F80FF00u, 0xFF00FFFF0000FF00u)
    CHECK(uint8x8_t, vaddhn_u16(vreinterpretq_u16_s16(s16), vreinterpretq_u16_u8(idx)), 0x202F8109FF3F9F8Fu, 0x0)
    CHECK(uint8x8_t, vraddhn_u16(vreinterpretq_u16_s16(s16), vreinterpretq_u16_u8(idx)), 0x20308109FF3F9F8Fu, 0x0)
    CHECK(int8x8_t, vrshrn_n_s16(s16, 8), 0x30FF010100008080u, 0x0)
    CHECK(uint8x8_t, vqrshrun_n_s16(s16, 1), 0xFF0080800000FF00u, 0x0)
    CHECK(int16x4_t, vqshrn_n_s32(s32, 16), 0xFFFE7FFF8000u, 0x0)
    CHECK(int16x4_t, vqrshrn_n_s32(s32, 1), 0x400080007FFF8000u, 0x0)
    CHECK(uint8x16_t, vshrq_n_u8(u8, 8), 0x0, 0x0)
    CHECK(int8x16_t, vshrq_n_s8(s8, 8), 0xFF0000FF0000FFu, 0xFF00FF00FF00FFu)
    CHECK(int8x16_t, vrshrq_n_s8(s8, 8), 0x0, 0x0)
    CHECK(uint8x16_t, vshlq_n_u8(u8, 7), 0x80008080008000u, 0x8000808000800080u)
    CHECK(int64x2_t, vrshrq_n_s64(s64, 64), 0x0, 0x0)
    CHECK(int16x8_t, vqshlq_n_s16(s16, 3), 0xFFF800007FFF8000u, 0x7FFFFBF8080007F8u)
    CHECK(uint16x8_t, vqshluq_n_s16(s16, 15), 0xFFFF0000u, 0xFFFF0000FFFFFFFFu)
    CHECK(uint8x16_t, vsraq_n_u8(u8, idx, 3), 0x4119050582820000u, 0x2DF05308D8656563u)
    CHECK(uint8x16_t, vrsraq_n_u8(u8, idx, 1), 0xA2311E118F880700u, 0x87F3651B08666867u)
    CHECK(uint8x16_t, vsriq_n_u8(u8, idx, 4), 0x2F14F3027181F000u, 0xFF04302C8606060u)
    CHECK(uint8x16_t, vsliq_n_u8(u8, idx, 4), 0xF201FE01FF00FF00u, 0xF500DF308158473u)
    CHECK(int8x16_t, vshlq_s8(s8, vreinterpretq_s8_u8(idx)), 0x2000000000000080u, 0xC0000000F20000u)
    CHECK(int8x16_t, vrshlq_s8(s8, vdupq_n_s8(-3)), 0x8F40D00000010F0u, 0x10000BFC04FF01F8u)
    CHECK(uint8x16_t, vqshlq_u8(u8, vreinterpretq_s8_u8(idx)), 0x11FFFFFFFFFFFF00u, 0xFFFFFF00CAFFFFu)
    CHECK(int64x2_t, vqrshlq_s64(s64, vdupq_n_s64(-1)), 0xC000000000000001u, 0x4000000000000000u)
    CHECK(int16x8_t, vshll_n_s8(vget_low_s8(s8), 8), 0xFF0000007F008000u, 0x40009C0064000100u)
    CHECK(uint16x8_t, vmovl_high_u8(u8), 0xC8006500640063u, 0xF00F0004D0003u)
    CHECK(uint16x8_t, vmull_u8(vget_low_u8(u8), vget_high_u8(u8)), 0x63383280639C0000u, 0x1FE0FF04C660003u)
    CHECK(poly16x8_t, vmull_p8(vreinterpret_p8_u8(vget_low_u8(u8)), vreinterpret_p8_u8(vget_high_u8(u8))),
          0x23B8328023DC0000u, 0x1FE0FF03B760003u)
    CHECK(uint8x16_t, vmlaq_u8(idx, u8, u8), 0x8361432120101000u, 0xD1055938C0DA1850u)
    CHECK(int32x4_t, vmlal_lane_s16(s32, vget_low_s16(s16), vget_low_s16(s16), 3),
          0x7FFF800080008000u, 0x8001FFFEEE90u)
    CHECK(int32x4_t, vmlsl_high_s16(s32, s16, s16), 0x7FFEFFFF7FFF01FFu, 0xF6EB134FFFFEAD8Fu)
    CHECK(int32x4_t, vmulq_n_s32(s32, 7), 0x7FFFFFF980000000u, 0x38000FFF885F0u)
    CHECK(uint16x8_t, vpaddlq_u8(u8), 0x3300FF00FF00FFu, 0xFF0050012D00C7u)
    CHECK(int32x4_t, vpadalq_s16(s32, s16), 0x7FFFFFFE7FFFFFFFu, 0xAFB8FFFEF08Fu)
    CHECK(uint8x16_t, vpaddq_u8(u8, idx), 0xFF502DC733FFFFFFu, 0xF55F810F3F5F2F0Fu)
    CHECK(int16x4_t, vpmax_s16(vget_low_s16(s16), vget_high_s16(s16)), 0x3039010000007FFFu, 0x0)
    CHECK(uint8_t, vmaxvq_u8(u8), 0xFF, 0x0)
    CHECK(int8_t, vminvq_s8(s8), 0x80, 0x0)
    CHECK(uint16_t, vaddvq_u16(vreinterpretq_u16_s16(s16)), 0x31B5, 0x0)
    CHECK(int32_t, vaddlvq_s16(s16), 0x31B5, 0x0)
    CHECK(uint8x16_t, vcgtq_s8(s8, vreinterpretq_s8_u8(idx)), 0xFF00FF000000FF00u, 0xFF00FF00FF000000u)
    CHECK(uint8x16_t, vtstq_u8(u8, vdupq_n_u8(17)), 0xFFFFFFFF00FF00u, 0xFFFFFFFF00FF00FFu)
    CHECK(uint64x2_t, vcltzq_s64(s64), 0xFFFFFFFFFFFFFFFFu, 0x0)
    CHECK(uint8x16_t, vcntq_u8(u8), 0x202070107010800u, 0x404040203040304u)
    CHECK(int16x8_t, vclzq_s16(s16), 0x1000010000u, 0x2000000070008u)
    CHECK(int32x4_t, vclsq_s32(s32), 0x0, 0xF0000000Eu)
    CHECK(uint8x16_t, vrbitq_u8(u8), 0x44887F80FE01FF00u, 0xF00FB2C013A626C6u)
    CHECK(uint8x16_t, vrev64q_u8(u8), 0xFF807F01FE1122u, 0x636465C8034DF00Fu)
    CHECK(uint8x16_t, vrev16q_u8(u8), 0x112201FE807F00FFu, 0xF00F034D65C86364u)
    CHECK(uint16x8_t, vrev32q_u16(vreinterpretq_u16_u8(u8)), 0xFE012211FF007F80u, 0x4D030FF06463C865u)
    CHECK(uint8x16_t, vbslq_u8(idx, u8, vreinterpretq_u8_s8(s8)), 0x229C7E01FF007F80u, 0xEFA4AD3A1F905C3u)
    CHECK(uint8x16_t, vbicq_u8(u8, idx), 0x11C0016080F000u, 0xFF04D0048646460u)
    CHECK(uint8x16_t, vornq_u8(u8, idx), 0x22BFFEDFFFEFFFFFu, 0xFFACFD3FFFFF7FBu)
    CHECK(uint8x16_t, vextq_u8(u8, idx, 15), 0x403F201F100F000Fu, 0x5302F80010807FFu)
    CHECK(uint8x16_t, vzip1q_u8(u8, idx), 0x1F7F10800FFF0000u, 0xFF2240113FFE2001u)
    CHECK(uint8x16_t, vuzp2q_u8(u8, idx), 0xF4DC86422FE7FFFu, 0xF0308008FF3F1F0Fu)
    CHECK(uint32x4_t, vtrn2q_u32(vreinterpretq_u32_u8(u8), vreinterpretq_u32_u8(idx)),
          0xFF403F202211FE01u, 0xF005302F0FF04D03u)
    CHECK(uint8x16_t, vqtbl1q_u8(u8, idx), 0xF00, 0xFE000000FF6322u)
    CHECK(uint8x16_t, vqtbx1q_u8(vdupq_n_u8(0xEE), u8, idx), 0xEEEEEEEEEEEE0F00u, 0xEEFEEEEEEEFF6322u)
    CHECK(uint8x16_t, vqtbl2q_u8(two, idx), 0x7E800F00, 0xFE000000FF6322u)
    CHECK(uint8x16_t, vqtbx4q_u8(vdupq_n_u8(0xEE), four, idx), 0xEEEE26AB865B360Bu, 0xEEC4FBD6EE30330Eu)
    CHECK(uint8x8_t, vtbl1_u8(vget_low_u8(u8), vget_high_u8(idx)), 0xFE000000FF0022u, 0x0)
    CHECK(uint8x8_t, vtbx2_u8(vdup_n_u8(0xEE), small, vget_low_u8(idx)), 0xEEEEEEEEEEEE0F00u, 0x0)
    CHECK(uint8x16_t, vsetq_lane_u8(0x5A, u8, 15), 0x2211FE017F80FF00u, 0x5AF04D03C8656463u)
    CHECK(uint16x8_t, vcopyq_laneq_u16(vreinterpretq_u16_u8(u8), 7, vreinterpretq_u16_u8(idx), 0),
          0x2211FE017F80FF00u, 0xF004D03C8656463u)
    CHECK(uint8x16_t, vdupq_laneq_u8(u8, 13), 0x4D4D4D4D4D4D4D4Du, 0x4D4D4D4D4D4D4D4Du)
    CHECK(uint8x16_t, vsqaddq_u8(u8, s8), 0x6200FF027E80FF00u, 0x8DEEA700E95E6923u)
    CHECK(int8x16_t, vuqaddq_s8(s8, u8), 0x62AD7F027E7F7F80u, 0x7F7F7FE27F5E6923u)
    CHECK(float32x4_t, vaddq_f32(f, g), 0x7F80000000000000u, 0xFF8000007FC00000u)
    CHECK(float32x4_t, vmulq_f32(f, g), 0x7FC0000080000000u, 0x7F8000007FC00000u)
    CHECK(float32x4_t, vdivq_f32(f, g), 0x7F8000007FC00000u, 0x7FC00000)
    CHECK(float32x4_t, vsqrtq_f32(f), 0x7F80000080000000u, 0x7FC000007FC00000u)
    CHECK(float32x4_t, vfmaq_f32(g, f, f), 0x7F80000000000000u, 0xFF8000007FC00000u)
    CHECK(float32x4_t, vfmsq_n_f32(h, h, 1.1f), 0x3EB33336BE800002u, 0xCE6E6B2CBCF5C294u)
    CHECK(float32x4_t, vminq_f32(f, g), 0x80000000u, 0xFF8000007FC00000u)
    CHECK(float32x4_t, vmaxq_f32(f, g), 0x7F80000000000000u, 0xBFC000007FC00000u)
    CHECK(float32x4_t, vminnmq_f32(f, g), 0x80000000u, 0xFF80000040000000u)
    CHECK(float32x4_t, vmaxnmq_f32(f, g), 0x7F80000000000000u, 0xBFC0000040000000u)
    CHECK(float32x4_t, vabdq_f32(h, g), 0x4060000040200000u, 0x7F8000003FD9999Au)
    CHECK(float32x4_t, vnegq_f32(f), 0xFF80000000000000u, 0x3FC00000FFC00000u)
    CHECK(float32x4_t, vmulxq_f32(vdupq_n_f32(-0.0f), f), 0xC000000000000000u, 0x7FC00000)
    CHECK(float32x4_t, vrecpeq_f32(h), 0xBE9200003ECC8000u, 0x2EDB800040550000u)
    CHECK(float32x4_t, vrecpsq_f32(h, h), 0xC1240000C0880000u, 0xE0AD78EC3FF47AE1u)
    CHECK(float32x4_t, vrsqrteq_f32(h), 0x7FC000003F218000u, 0x372780003FEA0000u)
    CHECK(float32x4_t, vrsqrtsq_f32(h, h), 0xC0940000BFD00000u, 0xE02D78EC3FBA3D71u)
    CHECK(uint32x4_t, vceqq_f32(f, f), 0xFFFFFFFFFFFFFFFFu, 0xFFFFFFFF00000000u)
    CHECK(uint32x4_t, vcageq_f32(h, g), 0xFFFFFFFFFFFFFFFFu, 0x0)
    CHECK(int32x4_t, vcvtq_s32_f32(f), 0x7FFFFFFF00000000u, 0xFFFFFFFF00000000u)
    CHECK(uint32x4_t, vcvtq_u32_f32(h), 0x2, 0xFFFFFFFF00000000u)
    CHECK(int32x4_t, vcvtnq_s32_f32(h), 0xFFFFFFFC00000002u, 0x7FFFFFFF00000000u)
    CHECK(int32x4_t, vcvtaq_s32_f32(h), 0xFFFFFFFC00000003u, 0x7FFFFFFF00000000u)
    CHECK(int32x4_t, vcvtmq_s32_f32(h), 0xFFFFFFFC00000002u, 0x7FFFFFFF00000000u)
    CHECK(int32x4_t, vcvtpq_s32_f32(h), 0xFFFFFFFD00000003u, 0x7FFFFFFF00000001u)
    CHECK(int32x4_t, vcvtq_n_s32_f32(h, 32), 0x800000007FFFFFFFu, 0x7FFFFFFF4CCCCD00u)
    CHECK(float32x4_t, vcvtq_n_f32_s32(s32, 31), 0x3F800000BF800000u, 0x37800000B808B800u)
    CHECK(float32x4_t, vcvtq_f32_u32(vreinterpretq_u32_s32(s32)), 0x4F0000004F000000u, 0x470000004F7FFEEFu)
    CHECK(float32x4_t, vrndnq_f32(h), 0xC080000040000000u, 0x501502F900000000u)
    CHECK(float32x4_t, vrndaq_f32(h), 0xC080000040400000u, 0x501502F900000000u)
    CHECK(float32x4_t, vrndmq_f32(h), 0xC080000040000000u, 0x501502F900000000u)
    CHECK(float32x4_t, vrndq_f32(h), 0xC040000040000000u, 0x501502F900000000u)
    CHECK(float64x2_t, vcvt_f64_f32(vget_low_f32(h)), 0x4004000000000000u, 0xC00C000000000000u)
    CHECK(float32x2_t, vcvtx_f32_f64(vdupq_n_f64(0.1)), 0x3DCCCCCD3DCCCCCDu, 0x0)
    CHECK(float64x2_t, vcvtq_f64_s64(s64), 0xC3E0000000000000u, 0x43E0000000000000u)
    CHECK(int64x2_t, vcvtq_s64_f64(vdupq_n_f64(-1e30)), 0x8000000000000000u, 0x8000000000000000u)
    CHECK(float32x4_t, vpaddq_f32(h, g), 0x501502F9BF800000u, 0xFF80000000000000u)
    CHECK(float32_t, vaddvq_f32(h), 0x501502F9, 0x0)
    CHECK(float32_t, vmaxnmvq_f32(f), 0x7F800000, 0x0)
    CHECK(float16x4_t, vcvt_f16_f32(h), 0x7C0034CDC3004100u, 0x0)
    CHECK(uint32_t, vgetq_lane_u32(vreinterpretq_u32_u8(u8), 3), 0xFF04D03, 0x0)
    CHECK(int16_t, vqaddh_s16(32767, 1), 0x7FFF, 0x0)
    CHECK(int64_t, vqshld_s64(-5, 63), 0x8000000000000000u, 0x0)
    CHECK(uint8x16_t, vld1q_u8(bytes + 3), 0x7D58330EE9C49F7Au, 0xA5805B3611ECC7A2u)
    CHECK(uint8x16_t, vld1q_lane_u8(bytes + 7, u8, 9), 0x2211FE017F80FF00u, 0xFF04D03C8650E63u)
    CHECK(uint16x8_t, vld1q_dup_u16((const uint16_t*)(bytes + 5)), 0xE9C4E9C4E9C4E9C4u, 0xE9C4E9C4E9C4E9C4u)
    CHECK(int32x4_t, vld1q_s32((const int32_t*)(bytes + 1)), 0x330EE9C49F7A5530u, 0x5B3611ECC7A27D58u)
    vst2q_u8(out, two);
    CHECK_MEMORY(0x8D0CE867356F5877u)
    vst3q_u8(out, vld3q_u8(bytes));
    CHECK_MEMORY(0x9C28678B812F4677u)
    vst4q_u8(out + 5, vld4q_u8(bytes));
    CHECK_MEMORY(0x7C3774EFDE0B1AC7u)
    vst4_u8(out + 1, vld4_u8(bytes + 1));
    CHECK_MEMORY(0x13458D5144ECA4A7u)
    vst1q_u8_x4(out + 3, four);
    CHECK_MEMORY(0xB06BB1F16A664FC7u)
    vst2q_u16((uint16_t*)(out + 2), vld2q_u16((const uint16_t*)bytes));
    CHECK_MEMORY(0xD2EF54F814158367u)
    vst3_lane_u8(out + 1, vld3_dup_u8(bytes + 9), 6);
    CHECK_MEMORY(0x78F938537D49C2E4u)
    vst4q_lane_u32((uint32_t*)out, vld4q_u32((const uint32_t*)bytes), 2);
    CHECK_MEMORY(0x3B7803413DBB6D17u)
    vst2_u8(out, vzip_u8(vget_low_u8(u8), vget_low_u8(idx)));
    CHECK_MEMORY(0xDE5C83ECF4E7D6B3u)
    vst2q_s16((int16_t*)out, vtrnq_s16(s16, vnegq_s16(s16)));
    CHECK_MEMORY(0xDE82A9CB874766CAu)
    vst1q_lane_f32((float*)(out + 1), h, 3);
    CHECK_MEMORY(0xC94263C5767F015u)
    vst1q_p8((poly8_t*)out, vreinterpretq_p8_u8(idx));
    CHECK_MEMORY(0x75C75F844D98AF03u)
    return 0;
}
