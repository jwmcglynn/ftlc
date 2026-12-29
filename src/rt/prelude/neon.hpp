// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

//@section-c arm_neon.h
// The Advanced SIMD intrinsics of the Arm C Language Extensions. Each is one instruction word with its registers left
// out: __builtin_ftl_va<n>(word, result, operands...) puts the operands in registers and fills them in (ir/a64_vops.h
// has the bits above the word). Those with a lane or shift argument are macros: front/intrinsic_macros.cpp.
#if defined(__aarch64__)
void __builtin_ftl_va1(long enc, void* d, const void* a);
void __builtin_ftl_va2(long enc, void* d, const void* a, const void* b);
void __builtin_ftl_va3(long enc, void* d, const void* a, const void* b, const void* c);
void __builtin_ftl_vald(long enc, void* d, const void* p);
void __builtin_ftl_vald1(long enc, void* d, const void* p, const void* a);
void __builtin_ftl_vast1(long enc, void* p, const void* a);
void __builtin_ftl_vast2(long enc, void* p, const void* a, const void* b);
void __builtin_ftl_vast3(long enc, void* p, const void* a, const void* b, const void* c);
void __builtin_ftl_vast4(long enc, void* p, const void* a, const void* b, const void* c, const void* d);
typedef float __ftl_float32_t;
typedef double __ftl_float64_t;
// The lexer declares float32_t and float64_t in the program (front/lexer_raw.cpp): std::float32_t is another type.
typedef _Float16 float16_t;
typedef uint8_t poly8_t;
typedef uint16_t poly16_t;
typedef uint64_t poly64_t;
// __ftl_e<s>: the element for the suffix <s>; __ftl_d<s> and __ftl_q<s>: vectors of 8 and 16 bytes. The polynomial
// types are the unsigned ones of their size.
#define __FTLN_VEC(T, E, s, d, q)                                                                              \
  typedef __ftl_gvec_size(8) E T##x##d##_t;                                                                    \
  typedef __ftl_gvec_size(16) E T##x##q##_t;                                                                   \
  __FTLN_TYPES(T, E, s, d, q)
#define __FTLN_TYPES(T, E, s, d, q)                                                                            \
  typedef E __ftl_e##s;                                                                                        \
  typedef T##x##d##_t __ftl_d##s;                                                                              \
  typedef T##x##q##_t __ftl_q##s;                                                                              \
  typedef struct T##x##d##x2_t { T##x##d##_t val[2]; } T##x##d##x2_t;                                          \
  typedef struct T##x##d##x3_t { T##x##d##_t val[3]; } T##x##d##x3_t;                                          \
  typedef struct T##x##d##x4_t { T##x##d##_t val[4]; } T##x##d##x4_t;                                          \
  typedef struct T##x##q##x2_t { T##x##q##_t val[2]; } T##x##q##x2_t;                                          \
  typedef struct T##x##q##x3_t { T##x##q##_t val[3]; } T##x##q##x3_t;                                          \
  typedef struct T##x##q##x4_t { T##x##q##_t val[4]; } T##x##q##x4_t;                                          \
  typedef T##x##d##x2_t __ftl_d2##s;                                                                           \
  typedef T##x##d##x3_t __ftl_d3##s;                                                                           \
  typedef T##x##d##x4_t __ftl_d4##s;                                                                           \
  typedef T##x##q##x2_t __ftl_q2##s;                                                                           \
  typedef T##x##q##x3_t __ftl_q3##s;                                                                           \
  typedef T##x##q##x4_t __ftl_q4##s;
__FTLN_VEC(int8, int8_t, s8, 8, 16) __FTLN_VEC(int16, int16_t, s16, 4, 8) __FTLN_VEC(int32, int32_t, s32, 2, 4) __FTLN_VEC(int64, int64_t, s64, 1, 2)
__FTLN_VEC(uint8, uint8_t, u8, 8, 16) __FTLN_VEC(uint16, uint16_t, u16, 4, 8) __FTLN_VEC(uint32, uint32_t, u32, 2, 4) __FTLN_VEC(uint64, uint64_t, u64, 1, 2)
__FTLN_VEC(float32, __ftl_float32_t, f32, 2, 4) __FTLN_VEC(float64, __ftl_float64_t, f64, 1, 2)
// _Float16 is a class here, not an arithmetic type: its vectors have no operators and no subscripts.
typedef struct float16x4_t { _Alignas(8) uint16_t __ftl_v[4]; } float16x4_t;
typedef struct float16x8_t { _Alignas(16) uint16_t __ftl_v[8]; } float16x8_t;
__FTLN_TYPES(float16, float16_t, f16, 4, 8)
#define __FTLN_POLY(T, U, s, d, q)                                                                             \
  typedef U##x##d##_t T##x##d##_t;                                                                             \
  typedef U##x##q##_t T##x##q##_t;                                                                             \
  typedef T##_t __ftl_e##s;                                                                                    \
  typedef T##x##d##_t __ftl_d##s;                                                                              \
  typedef T##x##q##_t __ftl_q##s;                                                                              \
  typedef U##x##d##x2_t T##x##d##x2_t; typedef U##x##d##x2_t __ftl_d2##s;                                      \
  typedef U##x##d##x3_t T##x##d##x3_t; typedef U##x##d##x3_t __ftl_d3##s;                                      \
  typedef U##x##d##x4_t T##x##d##x4_t; typedef U##x##d##x4_t __ftl_d4##s;                                      \
  typedef U##x##q##x2_t T##x##q##x2_t; typedef U##x##q##x2_t __ftl_q2##s;                                      \
  typedef U##x##q##x3_t T##x##q##x3_t; typedef U##x##q##x3_t __ftl_q3##s;                                      \
  typedef U##x##q##x4_t T##x##q##x4_t; typedef U##x##q##x4_t __ftl_q4##s;
__FTLN_POLY(poly8, uint8, p8, 8, 16) __FTLN_POLY(poly16, uint16, p16, 4, 8) __FTLN_POLY(poly64, uint64, p64, 1, 2)
// Related vectors: m the mask of a comparison, i the signed one; for the wide form of a long operation w (the
// elements twice as wide, in 16 or 8 bytes); n the narrow one, nu the narrow unsigned one.
#define __FTLN_REL(s, m, i) typedef __ftl_d##m __ftl_dm##s; typedef __ftl_q##m __ftl_qm##s; typedef __ftl_d##i __ftl_di##s; typedef __ftl_q##i __ftl_qi##s;
#define __FTLN_WIDE(s, w, u)                                                                                   \
  typedef __ftl_d##w __ftl_dw##s; typedef __ftl_q##w __ftl_qw##s; typedef __ftl_d##s __ftl_dn##w;              \
  typedef __ftl_q##s __ftl_qn##w; typedef __ftl_d##u __ftl_dnu##w; typedef __ftl_q##u __ftl_qnu##w;            \
  typedef __ftl_e##w __ftl_ew##s;
__FTLN_REL(s8, u8, s8) __FTLN_REL(s16, u16, s16) __FTLN_REL(s32, u32, s32) __FTLN_REL(s64, u64, s64)
__FTLN_REL(u8, u8, s8) __FTLN_REL(u16, u16, s16) __FTLN_REL(u32, u32, s32) __FTLN_REL(u64, u64, s64)
__FTLN_REL(f32, u32, s32) __FTLN_REL(f64, u64, s64) __FTLN_REL(p8, u8, s8) __FTLN_REL(p16, u16, s16)
__FTLN_REL(p64, u64, s64) __FTLN_REL(f16, u16, s16)
__FTLN_WIDE(s8, s16, u8) __FTLN_WIDE(s16, s32, u16) __FTLN_WIDE(s32, s64, u32) __FTLN_WIDE(u8, u16, u8)
__FTLN_WIDE(u16, u32, u16) __FTLN_WIDE(u32, u64, u32)

// The bits of a type: E its size and sign, Z its size, F its size for floating-point instructions, K the full-width
// form for one 64-bit element, which has none of its own.
#define __FTLN_Q (1L << 30)
#define __FTLN_U (1L << 29)
#define __FTLN_A (1L << 23)
#define __FTLN_Zs8 0L
#define __FTLN_Zs16 (1L << 22)
#define __FTLN_Zs32 (2L << 22)
#define __FTLN_Zs64 (3L << 22)
#define __FTLN_Zu8 __FTLN_Zs8
#define __FTLN_Zu16 __FTLN_Zs16
#define __FTLN_Zu32 __FTLN_Zs32
#define __FTLN_Zu64 __FTLN_Zs64
#define __FTLN_Zp8 __FTLN_Zs8
#define __FTLN_Zp16 __FTLN_Zs16
#define __FTLN_Zp64 __FTLN_Zs64
#define __FTLN_Zf16 __FTLN_Zs16
#define __FTLN_Zf32 __FTLN_Zs32
#define __FTLN_Zf64 __FTLN_Zs64
#define __FTLN_Es8 __FTLN_Zs8
#define __FTLN_Es16 __FTLN_Zs16
#define __FTLN_Es32 __FTLN_Zs32
#define __FTLN_Es64 __FTLN_Zs64
#define __FTLN_Eu8 (__FTLN_U | __FTLN_Zs8)
#define __FTLN_Eu16 (__FTLN_U | __FTLN_Zs16)
#define __FTLN_Eu32 (__FTLN_U | __FTLN_Zs32)
#define __FTLN_Eu64 (__FTLN_U | __FTLN_Zs64)
#define __FTLN_Ef32 0L
#define __FTLN_Ef64 (1L << 22)
#define __FTLN_Ks8 0L
#define __FTLN_Ks16 0L
#define __FTLN_Ks32 0L
#define __FTLN_Ks64 __FTLN_Q
#define __FTLN_Ku8 0L
#define __FTLN_Ku16 0L
#define __FTLN_Ku32 0L
#define __FTLN_Ku64 __FTLN_Q
#define __FTLN_Kf32 0L
#define __FTLN_Kf64 __FTLN_Q
#define __FTLN_Kp8 0L
#define __FTLN_Kp16 0L
#define __FTLN_Kp64 __FTLN_Q
#define __FTLN_Kf16 0L
// Above the word: what the result r and the operands a, b, c are, a whole vector (0), D or S, W, X.
#define __FTLN_r(x) ((long)(x) << 32)
#define __FTLN_a(x) ((long)(x) << 35)
#define __FTLN_b(x) ((long)(x) << 38)
#define __FTLN_c(x) ((long)(x) << 41)
#define __FTLN_TIED (1L << 44)
#define __FTLN_PAIR (1L << 45)
#define __FTLN_LOW (1L << 46)
#define __FTLN_LIST(n) (1L << 47 | (long)((n) - 1) << 48)
#define __FTLN_HIGH (1L << 50)
#define __FTLN_SHORTER (1L << 51)
#define __FTLN_NTH(k) ((long)(k) << 52)
#define __FTLN_DD (__FTLN_r(1) | __FTLN_a(1))
#define __FTLN_DDD (__FTLN_DD | __FTLN_b(1))
#define __FTLN_DDDD (__FTLN_DDD | __FTLN_c(1))
// The words by instruction group and opcode: three registers of one type, one register, across lanes, long or narrow.
#define __FTLN_3S(o) (0x0E200400L | (long)(o) << 11)
#define __FTLN_2M(o) (0x0E200800L | (long)(o) << 12)
#define __FTLN_AL(o) (0x0E300800L | (long)(o) << 12)
#define __FTLN_3D(o) (0x0E200000L | (long)(o) << 12)
#define __FTLN_PM(o) (0x0E000800L | (long)(o) << 12)

#define __FTLN_1(name, R, A, e) inline R name(A a) { R r; __builtin_ftl_va1(e, &r, &a); return r; }
#define __FTLN_2(name, R, A, B, e) inline R name(A a, B b) { R r; __builtin_ftl_va2(e, &r, &a, &b); return r; }
#define __FTLN_3(name, R, A, B, C, e) inline R name(A a, B b, C c) { R r; __builtin_ftl_va3(e, &r, &a, &b, &c); return r; }
// For both widths: __FTLN_T<operands>(name, suffix, word), the operands and the result all of one type.
#define __FTLN_T1(n, s, e) __FTLN_1(v##n##_##s, __ftl_d##s, __ftl_d##s, (e) | __FTLN_K##s | __FTLN_DD) __FTLN_1(v##n##q_##s, __ftl_q##s, __ftl_q##s, (e) | __FTLN_Q)
#define __FTLN_T2(n, s, e)                                                                                     \
  __FTLN_2(v##n##_##s, __ftl_d##s, __ftl_d##s, __ftl_d##s, (e) | __FTLN_K##s | __FTLN_DDD)                     \
  __FTLN_2(v##n##q_##s, __ftl_q##s, __ftl_q##s, __ftl_q##s, (e) | __FTLN_Q)
#define __FTLN_T3(n, s, e)                                                                                     \
  __FTLN_3(v##n##_##s, __ftl_d##s, __ftl_d##s, __ftl_d##s, __ftl_d##s, (e) | __FTLN_K##s | __FTLN_DDDD | __FTLN_TIED) \
  __FTLN_3(v##n##q_##s, __ftl_q##s, __ftl_q##s, __ftl_q##s, __ftl_q##s, (e) | __FTLN_Q | __FTLN_TIED)
#define __FTLN_E1(n, s, e) __FTLN_T1(n, s, (e) | __FTLN_E##s)
#define __FTLN_Z1(n, s, e) __FTLN_T1(n, s, (e) | __FTLN_Z##s)
#define __FTLN_E2(n, s, e) __FTLN_T2(n, s, (e) | __FTLN_E##s)
#define __FTLN_Z2(n, s, e) __FTLN_T2(n, s, (e) | __FTLN_Z##s)
#define __FTLN_E3(n, s, e) __FTLN_T3(n, s, (e) | __FTLN_E##s)
#define __FTLN_Z3(n, s, e) __FTLN_T3(n, s, (e) | __FTLN_Z##s)
#define __FTLN_FOR_S3(M, n, e) M(n, s8, e) M(n, s16, e) M(n, s32, e)
#define __FTLN_FOR_U3(M, n, e) M(n, u8, e) M(n, u16, e) M(n, u32, e)
#define __FTLN_FOR_6(M, n, e) __FTLN_FOR_S3(M, n, e) __FTLN_FOR_U3(M, n, e)
#define __FTLN_FOR_S4(M, n, e) __FTLN_FOR_S3(M, n, e) M(n, s64, e)
#define __FTLN_FOR_8(M, n, e) __FTLN_FOR_6(M, n, e) M(n, s64, e) M(n, u64, e)
#define __FTLN_FOR_F(M, n, e) M(n, f32, e) M(n, f64, e)

__FTLN_FOR_8(__FTLN_Z2, add, __FTLN_3S(16)) __FTLN_FOR_8(__FTLN_Z2, sub, __FTLN_U | __FTLN_3S(16))
__FTLN_FOR_6(__FTLN_Z2, mul, __FTLN_3S(19)) __FTLN_FOR_6(__FTLN_Z3, mla, __FTLN_3S(18)) __FTLN_FOR_6(__FTLN_Z3, mls, __FTLN_U | __FTLN_3S(18))
__FTLN_T2(mul, p8, __FTLN_U | __FTLN_3S(19))
__FTLN_FOR_8(__FTLN_E2, qadd, __FTLN_3S(1)) __FTLN_FOR_8(__FTLN_E2, qsub, __FTLN_3S(5))
__FTLN_FOR_6(__FTLN_E2, hadd, __FTLN_3S(0)) __FTLN_FOR_6(__FTLN_E2, rhadd, __FTLN_3S(2)) __FTLN_FOR_6(__FTLN_E2, hsub, __FTLN_3S(4))
__FTLN_FOR_6(__FTLN_E2, max, __FTLN_3S(12)) __FTLN_FOR_6(__FTLN_E2, min, __FTLN_3S(13))
__FTLN_FOR_6(__FTLN_E2, abd, __FTLN_3S(14)) __FTLN_FOR_6(__FTLN_E3, aba, __FTLN_3S(15))
__FTLN_E2(qdmulh, s16, __FTLN_3S(22)) __FTLN_E2(qdmulh, s32, __FTLN_3S(22))
__FTLN_E2(qrdmulh, s16, __FTLN_U | __FTLN_3S(22)) __FTLN_E2(qrdmulh, s32, __FTLN_U | __FTLN_3S(22))
#define __FTLN_ACC(n, t, s, e)                                                                                 \
  __FTLN_2(v##n##_##t##s, __ftl_d##t##s, __ftl_d##t##s, __ftl_d##e##s, __FTLN_2M(3) | __FTLN_E##t##s | __FTLN_K##t##s | __FTLN_DDD | __FTLN_TIED) \
  __FTLN_2(v##n##q_##t##s, __ftl_q##t##s, __ftl_q##t##s, __ftl_q##e##s, __FTLN_2M(3) | __FTLN_E##t##s | __FTLN_Q | __FTLN_TIED)
__FTLN_ACC(uqadd, s, 8, u) __FTLN_ACC(uqadd, s, 16, u) __FTLN_ACC(uqadd, s, 32, u) __FTLN_ACC(uqadd, s, 64, u)
__FTLN_ACC(sqadd, u, 8, s) __FTLN_ACC(sqadd, u, 16, s) __FTLN_ACC(sqadd, u, 32, s) __FTLN_ACC(sqadd, u, 64, s)
// Shifts by a register: the count is signed, and negative counts shift right.
#define __FTLN_SHIFT(n, s, e)                                                                                  \
  __FTLN_2(v##n##_##s, __ftl_d##s, __ftl_d##s, __ftl_di##s, (e) | __FTLN_E##s | __FTLN_K##s | __FTLN_DDD)      \
  __FTLN_2(v##n##q_##s, __ftl_q##s, __ftl_q##s, __ftl_qi##s, (e) | __FTLN_E##s | __FTLN_Q)
__FTLN_FOR_8(__FTLN_SHIFT, shl, __FTLN_3S(8)) __FTLN_FOR_8(__FTLN_SHIFT, qshl, __FTLN_3S(9))
__FTLN_FOR_8(__FTLN_SHIFT, rshl, __FTLN_3S(10)) __FTLN_FOR_8(__FTLN_SHIFT, qrshl, __FTLN_3S(11))
// Comparisons.
#define __FTLN_CMP(n, s, e)                                                                                    \
  __FTLN_2(v##n##_##s, __ftl_dm##s, __ftl_d##s, __ftl_d##s, (e) | __FTLN_K##s | __FTLN_DDD)                    \
  __FTLN_2(v##n##q_##s, __ftl_qm##s, __ftl_q##s, __ftl_q##s, (e) | __FTLN_Q)
#define __FTLN_SWAP(n, s, m)                                                                                   \
  inline __ftl_dm##s v##n##_##s(__ftl_d##s a, __ftl_d##s b) { return v##m##_##s(b, a); }                       \
  inline __ftl_qm##s v##n##q_##s(__ftl_q##s a, __ftl_q##s b) { return v##m##q_##s(b, a); }
#define __FTLN_ECMP(n, s, e) __FTLN_CMP(n, s, (e) | __FTLN_E##s)
#define __FTLN_ZCMP(n, s, e) __FTLN_CMP(n, s, (e) | __FTLN_Z##s)
__FTLN_FOR_8(__FTLN_ECMP, cgt, __FTLN_3S(6)) __FTLN_FOR_8(__FTLN_ECMP, cge, __FTLN_3S(7))
__FTLN_FOR_8(__FTLN_ZCMP, ceq, __FTLN_U | __FTLN_3S(17)) __FTLN_FOR_8(__FTLN_ZCMP, tst, __FTLN_3S(17))
__FTLN_ZCMP(ceq, p8, __FTLN_U | __FTLN_3S(17)) __FTLN_ZCMP(tst, p8, __FTLN_3S(17))
__FTLN_ZCMP(ceq, p64, __FTLN_U | __FTLN_3S(17)) __FTLN_ZCMP(tst, p64, __FTLN_3S(17))
__FTLN_FOR_F(__FTLN_ECMP, ceq, __FTLN_3S(28)) __FTLN_FOR_F(__FTLN_ECMP, cge, __FTLN_U | __FTLN_3S(28))
__FTLN_FOR_F(__FTLN_ECMP, cgt, __FTLN_U | __FTLN_A | __FTLN_3S(28))
__FTLN_FOR_F(__FTLN_ECMP, cage, __FTLN_U | __FTLN_3S(29)) __FTLN_FOR_F(__FTLN_ECMP, cagt, __FTLN_U | __FTLN_A | __FTLN_3S(29))
__FTLN_FOR_8(__FTLN_SWAP, clt, cgt) __FTLN_FOR_8(__FTLN_SWAP, cle, cge) __FTLN_FOR_F(__FTLN_SWAP, clt, cgt)
__FTLN_FOR_F(__FTLN_SWAP, cle, cge) __FTLN_FOR_F(__FTLN_SWAP, calt, cagt) __FTLN_FOR_F(__FTLN_SWAP, cale, cage)
#define __FTLN_CMP0(n, s, e)                                                                                   \
  __FTLN_1(v##n##_##s, __ftl_dm##s, __ftl_d##s, (e) | __FTLN_K##s | __FTLN_DD)                                 \
  __FTLN_1(v##n##q_##s, __ftl_qm##s, __ftl_q##s, (e) | __FTLN_Q)
#define __FTLN_ZCMP0(n, s, e) __FTLN_CMP0(n, s, (e) | __FTLN_Z##s)
#define __FTLN_FCMP0(n, s, e) __FTLN_CMP0(n, s, (e) | __FTLN_A | __FTLN_E##s)
__FTLN_FOR_8(__FTLN_ZCMP0, ceqz, __FTLN_2M(9)) __FTLN_FOR_S4(__FTLN_ZCMP0, cgtz, __FTLN_2M(8))
__FTLN_FOR_S4(__FTLN_ZCMP0, cgez, __FTLN_U | __FTLN_2M(8)) __FTLN_FOR_S4(__FTLN_ZCMP0, clez, __FTLN_U | __FTLN_2M(9))
__FTLN_FOR_S4(__FTLN_ZCMP0, cltz, __FTLN_2M(10)) __FTLN_ZCMP0(ceqz, p8, __FTLN_2M(9)) __FTLN_ZCMP0(ceqz, p64, __FTLN_2M(9))
__FTLN_FOR_F(__FTLN_FCMP0, cgtz, __FTLN_2M(12)) __FTLN_FOR_F(__FTLN_FCMP0, cgez, __FTLN_U | __FTLN_2M(12))
__FTLN_FOR_F(__FTLN_FCMP0, ceqz, __FTLN_2M(13)) __FTLN_FOR_F(__FTLN_FCMP0, clez, __FTLN_U | __FTLN_2M(13))
__FTLN_FOR_F(__FTLN_FCMP0, cltz, __FTLN_2M(14))
// Bits. A select keeps the mask in the result's register.
__FTLN_FOR_8(__FTLN_T2, and, __FTLN_3S(3)) __FTLN_FOR_8(__FTLN_T2, bic, __FTLN_Zs16 | __FTLN_3S(3))
__FTLN_FOR_8(__FTLN_T2, orr, __FTLN_Zs32 | __FTLN_3S(3)) __FTLN_FOR_8(__FTLN_T2, orn, __FTLN_Zs64 | __FTLN_3S(3))
__FTLN_FOR_8(__FTLN_T2, eor, __FTLN_U | __FTLN_3S(3))
#define __FTLN_SELECT(n, s, e)                                                                                 \
  __FTLN_3(v##n##_##s, __ftl_d##s, __ftl_dm##s, __ftl_d##s, __ftl_d##s, (e) | __FTLN_DDDD | __FTLN_TIED)       \
  __FTLN_3(v##n##q_##s, __ftl_q##s, __ftl_qm##s, __ftl_q##s, __ftl_q##s, (e) | __FTLN_Q | __FTLN_TIED)
#define __FTLN_BSL (__FTLN_U | __FTLN_Zs16 | __FTLN_3S(3))
__FTLN_FOR_8(__FTLN_SELECT, bsl, __FTLN_BSL) __FTLN_FOR_F(__FTLN_SELECT, bsl, __FTLN_BSL) __FTLN_SELECT(bsl, p8, __FTLN_BSL)
__FTLN_SELECT(bsl, p16, __FTLN_BSL) __FTLN_SELECT(bsl, p64, __FTLN_BSL) __FTLN_SELECT(bsl, f16, __FTLN_BSL)
#define __FTLN_NOT (__FTLN_U | __FTLN_2M(5))
__FTLN_FOR_6(__FTLN_T1, mvn, __FTLN_NOT) __FTLN_T1(mvn, p8, __FTLN_NOT)
__FTLN_T1(cnt, s8, __FTLN_2M(5)) __FTLN_T1(cnt, u8, __FTLN_2M(5)) __FTLN_T1(cnt, p8, __FTLN_2M(5))
__FTLN_T1(rbit, s8, __FTLN_Zs16 | __FTLN_NOT) __FTLN_T1(rbit, u8, __FTLN_Zs16 | __FTLN_NOT) __FTLN_T1(rbit, p8, __FTLN_Zs16 | __FTLN_NOT)
__FTLN_FOR_6(__FTLN_Z1, clz, __FTLN_U | __FTLN_2M(4)) __FTLN_FOR_S3(__FTLN_Z1, cls, __FTLN_2M(4))
inline int8x8_t vcls_u8(uint8x8_t a) { return vcls_s8((int8x8_t)a); }
inline int16x4_t vcls_u16(uint16x4_t a) { return vcls_s16((int16x4_t)a); }
inline int32x2_t vcls_u32(uint32x2_t a) { return vcls_s32((int32x2_t)a); }
inline int8x16_t vclsq_u8(uint8x16_t a) { return vclsq_s8((int8x16_t)a); }
inline int16x8_t vclsq_u16(uint16x8_t a) { return vclsq_s16((int16x8_t)a); }
inline int32x4_t vclsq_u32(uint32x4_t a) { return vclsq_s32((int32x4_t)a); }
__FTLN_Z1(rev16, s8, __FTLN_2M(1)) __FTLN_Z1(rev16, u8, __FTLN_2M(1)) __FTLN_Z1(rev16, p8, __FTLN_2M(1))
#define __FTLN_REV32 (__FTLN_U | __FTLN_2M(0))
__FTLN_Z1(rev32, s8, __FTLN_REV32) __FTLN_Z1(rev32, u8, __FTLN_REV32) __FTLN_Z1(rev32, p8, __FTLN_REV32)
__FTLN_Z1(rev32, s16, __FTLN_REV32) __FTLN_Z1(rev32, u16, __FTLN_REV32) __FTLN_Z1(rev32, p16, __FTLN_REV32)
__FTLN_FOR_6(__FTLN_Z1, rev64, __FTLN_2M(0)) __FTLN_Z1(rev64, p8, __FTLN_2M(0)) __FTLN_Z1(rev64, p16, __FTLN_2M(0))
__FTLN_Z1(rev64, f16, __FTLN_2M(0)) __FTLN_Z1(rev64, f32, __FTLN_2M(0))
// One operand.
__FTLN_FOR_S4(__FTLN_Z1, abs, __FTLN_2M(11)) __FTLN_FOR_S4(__FTLN_Z1, neg, __FTLN_U | __FTLN_2M(11))
__FTLN_FOR_S4(__FTLN_Z1, qabs, __FTLN_2M(7)) __FTLN_FOR_S4(__FTLN_Z1, qneg, __FTLN_U | __FTLN_2M(7))
__FTLN_FOR_F(__FTLN_E1, abs, __FTLN_A | __FTLN_2M(15)) __FTLN_FOR_F(__FTLN_E1, neg, __FTLN_U | __FTLN_A | __FTLN_2M(15))
__FTLN_FOR_F(__FTLN_E1, sqrt, __FTLN_U | __FTLN_A | __FTLN_2M(31))
__FTLN_FOR_F(__FTLN_E1, recpe, __FTLN_A | __FTLN_2M(29)) __FTLN_FOR_F(__FTLN_E1, rsqrte, __FTLN_U | __FTLN_A | __FTLN_2M(29))
__FTLN_T1(recpe, u32, __FTLN_A | __FTLN_2M(28)) __FTLN_T1(rsqrte, u32, __FTLN_U | __FTLN_A | __FTLN_2M(28))
__FTLN_FOR_F(__FTLN_E1, rndn, __FTLN_2M(24)) __FTLN_FOR_F(__FTLN_E1, rnda, __FTLN_U | __FTLN_2M(24))
__FTLN_FOR_F(__FTLN_E1, rndp, __FTLN_A | __FTLN_2M(24)) __FTLN_FOR_F(__FTLN_E1, rndm, __FTLN_2M(25))
__FTLN_FOR_F(__FTLN_E1, rndx, __FTLN_U | __FTLN_2M(25)) __FTLN_FOR_F(__FTLN_E1, rnd, __FTLN_A | __FTLN_2M(25))
__FTLN_FOR_F(__FTLN_E1, rndi, __FTLN_U | __FTLN_A | __FTLN_2M(25))
// Floating point.
__FTLN_FOR_F(__FTLN_E2, add, __FTLN_3S(26)) __FTLN_FOR_F(__FTLN_E2, sub, __FTLN_A | __FTLN_3S(26))
__FTLN_FOR_F(__FTLN_E2, mul, __FTLN_U | __FTLN_3S(27)) __FTLN_FOR_F(__FTLN_E2, div, __FTLN_U | __FTLN_3S(31))
__FTLN_FOR_F(__FTLN_E2, mulx, __FTLN_3S(27)) __FTLN_FOR_F(__FTLN_E2, abd, __FTLN_U | __FTLN_A | __FTLN_3S(26))
__FTLN_FOR_F(__FTLN_E2, max, __FTLN_3S(30)) __FTLN_FOR_F(__FTLN_E2, min, __FTLN_A | __FTLN_3S(30))
__FTLN_FOR_F(__FTLN_E2, maxnm, __FTLN_3S(24)) __FTLN_FOR_F(__FTLN_E2, minnm, __FTLN_A | __FTLN_3S(24))
__FTLN_FOR_F(__FTLN_E2, recps, __FTLN_3S(31)) __FTLN_FOR_F(__FTLN_E2, rsqrts, __FTLN_A | __FTLN_3S(31))
__FTLN_FOR_F(__FTLN_E3, fma, __FTLN_3S(25)) __FTLN_FOR_F(__FTLN_E3, fms, __FTLN_A | __FTLN_3S(25))
#define __FTLN_MLA(n, s, m) __FTLN_MLA1(n##_##s, __ftl_d##s, m##_##s) __FTLN_MLA1(n##q_##s, __ftl_q##s, m##q_##s)
#define __FTLN_MLA1(n, T, m) inline T v##n(T a, T b, T c) { return v##m(a, b, c); }
__FTLN_FOR_F(__FTLN_MLA, mla, fma) __FTLN_FOR_F(__FTLN_MLA, mls, fms)
// Conversions.
#define __FTLN_CVT(n, t, s, e)                                                                                 \
  __FTLN_1(v##n##_##t##_##s, __ftl_d##t, __ftl_d##s, (e) | __FTLN_K##s | __FTLN_DD)                            \
  __FTLN_1(v##n##q_##t##_##s, __ftl_q##t, __ftl_q##s, (e) | __FTLN_Q)
#define __FTLN_CVTI(n, e)                                                                                      \
  __FTLN_CVT(n, s32, f32, e) __FTLN_CVT(n, u32, f32, __FTLN_U | (e))                                           \
  __FTLN_CVT(n, s64, f64, __FTLN_Ef64 | (e)) __FTLN_CVT(n, u64, f64, __FTLN_U | __FTLN_Ef64 | (e))
__FTLN_CVTI(cvt, __FTLN_A | __FTLN_2M(27)) __FTLN_CVTI(cvtn, __FTLN_2M(26)) __FTLN_CVTI(cvtm, __FTLN_2M(27))
__FTLN_CVTI(cvtp, __FTLN_A | __FTLN_2M(26)) __FTLN_CVTI(cvta, __FTLN_2M(28))
__FTLN_CVT(cvt, f32, s32, __FTLN_2M(29)) __FTLN_CVT(cvt, f32, u32, __FTLN_U | __FTLN_2M(29))
__FTLN_CVT(cvt, f64, s64, __FTLN_Ef64 | __FTLN_2M(29)) __FTLN_CVT(cvt, f64, u64, __FTLN_U | __FTLN_Ef64 | __FTLN_2M(29))
__FTLN_1(vcvt_f64_f32, float64x2_t, float32x2_t, __FTLN_Ef64 | __FTLN_2M(23) | __FTLN_a(1) | __FTLN_HIGH)
__FTLN_1(vcvt_high_f64_f32, float64x2_t, float32x4_t, __FTLN_Q | __FTLN_Ef64 | __FTLN_2M(23))
__FTLN_1(vcvt_f32_f16, float32x4_t, float16x4_t, __FTLN_2M(23) | __FTLN_a(1) | __FTLN_HIGH)
__FTLN_1(vcvt_high_f32_f16, float32x4_t, float16x8_t, __FTLN_Q | __FTLN_2M(23))
#define __FTLN_NARROW(n, h, R, T, A, e)                                                                        \
  __FTLN_1(n, R, A, (e) | __FTLN_r(1) | __FTLN_SHORTER) __FTLN_2(h, T, R, A, (e) | __FTLN_Q | __FTLN_a(1) | __FTLN_TIED)
__FTLN_NARROW(vcvt_f32_f64, vcvt_high_f32_f64, float32x2_t, float32x4_t, float64x2_t, __FTLN_Ef64 | __FTLN_2M(22))
__FTLN_NARROW(vcvtx_f32_f64, vcvtx_high_f32_f64, float32x2_t, float32x4_t, float64x2_t, __FTLN_U | __FTLN_Ef64 | __FTLN_2M(22))
__FTLN_NARROW(vcvt_f16_f32, vcvt_high_f16_f32, float16x4_t, float16x8_t, float32x4_t, __FTLN_2M(22))
// Long, wide and narrow operations, and their forms for the upper halves. s is the narrow type.
#define __FTLN_ELONG(s) __FTLN_E##s
#define __FTLN_LONG(n, s, e)                                                                                   \
  __FTLN_2(v##n##_##s, __ftl_qw##s, __ftl_d##s, __ftl_d##s, (e) | __FTLN_E##s | __FTLN_a(1) | __FTLN_b(1) | __FTLN_HIGH) \
  __FTLN_2(v##n##_high_##s, __ftl_qw##s, __ftl_q##s, __ftl_q##s, (e) | __FTLN_E##s | __FTLN_Q)
#define __FTLN_WIDER(n, s, e)                                                                                  \
  __FTLN_2(v##n##_##s, __ftl_qw##s, __ftl_qw##s, __ftl_d##s, (e) | __FTLN_E##s | __FTLN_b(1) | __FTLN_HIGH)    \
  __FTLN_2(v##n##_high_##s, __ftl_qw##s, __ftl_qw##s, __ftl_q##s, (e) | __FTLN_E##s | __FTLN_Q)
#define __FTLN_LONG3(n, s, e)                                                                                  \
  __FTLN_3(v##n##_##s, __ftl_qw##s, __ftl_qw##s, __ftl_d##s, __ftl_d##s, (e) | __FTLN_E##s | __FTLN_b(1) | __FTLN_c(1) | __FTLN_TIED | __FTLN_HIGH) \
  __FTLN_3(v##n##_high_##s, __ftl_qw##s, __ftl_qw##s, __ftl_q##s, __ftl_q##s, (e) | __FTLN_E##s | __FTLN_Q | __FTLN_TIED)
__FTLN_FOR_6(__FTLN_LONG, addl, __FTLN_3D(0)) __FTLN_FOR_6(__FTLN_LONG, subl, __FTLN_3D(2)) __FTLN_FOR_6(__FTLN_LONG, abdl, __FTLN_3D(7))
__FTLN_FOR_6(__FTLN_LONG, mull, __FTLN_3D(12)) __FTLN_FOR_6(__FTLN_WIDER, addw, __FTLN_3D(1)) __FTLN_FOR_6(__FTLN_WIDER, subw, __FTLN_3D(3))
__FTLN_FOR_6(__FTLN_LONG3, abal, __FTLN_3D(5)) __FTLN_FOR_6(__FTLN_LONG3, mlal, __FTLN_3D(8)) __FTLN_FOR_6(__FTLN_LONG3, mlsl, __FTLN_3D(10))
__FTLN_LONG(qdmull, s16, __FTLN_3D(13)) __FTLN_LONG(qdmull, s32, __FTLN_3D(13)) __FTLN_LONG3(qdmlal, s16, __FTLN_3D(9))
__FTLN_LONG3(qdmlal, s32, __FTLN_3D(9)) __FTLN_LONG3(qdmlsl, s16, __FTLN_3D(11)) __FTLN_LONG3(qdmlsl, s32, __FTLN_3D(11))
__FTLN_2(vmull_p8, poly16x8_t, poly8x8_t, poly8x8_t, __FTLN_3D(14) | __FTLN_a(1) | __FTLN_b(1) | __FTLN_HIGH)
__FTLN_2(vmull_high_p8, poly16x8_t, poly8x16_t, poly8x16_t, __FTLN_3D(14) | __FTLN_Q)
// s is the wide type here.
#define __FTLN_HALF(n, s, z, e)                                                                                \
  __FTLN_2(v##n##_##s, __ftl_dn##s, __ftl_q##s, __ftl_q##s, (e) | __FTLN_Z##z | __FTLN_r(1) | __FTLN_SHORTER)  \
  __FTLN_3(v##n##_high_##s, __ftl_qn##s, __ftl_dn##s, __ftl_q##s, __ftl_q##s, (e) | __FTLN_Z##z | __FTLN_Q | __FTLN_a(1) | __FTLN_TIED)
#define __FTLN_HALF6(n, e)                                                                                     \
  __FTLN_HALF(n, s16, s8, e) __FTLN_HALF(n, s32, s16, e) __FTLN_HALF(n, s64, s32, e) __FTLN_HALF(n, u16, u8, e) \
  __FTLN_HALF(n, u32, u16, e) __FTLN_HALF(n, u64, u32, e)
__FTLN_HALF6(addhn, __FTLN_3D(4)) __FTLN_HALF6(raddhn, __FTLN_U | __FTLN_3D(4))
__FTLN_HALF6(subhn, __FTLN_3D(6)) __FTLN_HALF6(rsubhn, __FTLN_U | __FTLN_3D(6))
#define __FTLN_SHORT(n, u, s, e) __FTLN_NARROW(v##n##_##s, v##n##_high_##s, __ftl_dn##u##s, __ftl_qn##u##s, __ftl_q##s, e)
#define __FTLN_SHORT3(n, u, a, b, c, e)                                                                        \
  __FTLN_SHORT(n, u, a, (e) | __FTLN_Zs8) __FTLN_SHORT(n, u, b, (e) | __FTLN_Zs16) __FTLN_SHORT(n, u, c, (e) | __FTLN_Zs32)
__FTLN_SHORT3(movn, , s16, s32, s64, __FTLN_2M(18)) __FTLN_SHORT3(movn, , u16, u32, u64, __FTLN_2M(18))
__FTLN_SHORT3(qmovn, , s16, s32, s64, __FTLN_2M(20)) __FTLN_SHORT3(qmovn, , u16, u32, u64, __FTLN_U | __FTLN_2M(20))
__FTLN_SHORT3(qmovun, u, s16, s32, s64, __FTLN_U | __FTLN_2M(18))
#define __FTLN_MOVL(s, e)                                                                                      \
  __FTLN_1(vmovl_##s, __ftl_qw##s, __ftl_d##s, 0x0F00A400L | (e) | __FTLN_a(1) | __FTLN_HIGH)                  \
  __FTLN_1(vmovl_high_##s, __ftl_qw##s, __ftl_q##s, 0x4F00A400L | (e))
__FTLN_MOVL(s8, 8L << 16) __FTLN_MOVL(s16, 16L << 16) __FTLN_MOVL(s32, 32L << 16)
__FTLN_MOVL(u8, __FTLN_U | 8L << 16) __FTLN_MOVL(u16, __FTLN_U | 16L << 16) __FTLN_MOVL(u32, __FTLN_U | 32L << 16)
// Pairs of neighbours, and across a vector.
#define __FTLN_ONLYQ2(n, s, e) __FTLN_2(v##n##q_##s, __ftl_q##s, __ftl_q##s, __ftl_q##s, (e) | __FTLN_Q)
__FTLN_FOR_6(__FTLN_Z2, padd, __FTLN_3S(23)) __FTLN_FOR_6(__FTLN_E2, pmax, __FTLN_3S(20)) __FTLN_FOR_6(__FTLN_E2, pmin, __FTLN_3S(21))
__FTLN_ONLYQ2(padd, s64, __FTLN_Zs64 | __FTLN_3S(23)) __FTLN_ONLYQ2(padd, u64, __FTLN_Zs64 | __FTLN_3S(23))
__FTLN_E2(padd, f32, __FTLN_U | __FTLN_3S(26)) __FTLN_ONLYQ2(padd, f64, __FTLN_U | __FTLN_Ef64 | __FTLN_3S(26))
__FTLN_E2(pmax, f32, __FTLN_U | __FTLN_3S(30)) __FTLN_ONLYQ2(pmax, f64, __FTLN_U | __FTLN_Ef64 | __FTLN_3S(30))
__FTLN_E2(pmin, f32, __FTLN_U | __FTLN_A | __FTLN_3S(30)) __FTLN_ONLYQ2(pmin, f64, __FTLN_U | __FTLN_A | __FTLN_Ef64 | __FTLN_3S(30))
__FTLN_E2(pmaxnm, f32, __FTLN_U | __FTLN_3S(24)) __FTLN_ONLYQ2(pmaxnm, f64, __FTLN_U | __FTLN_Ef64 | __FTLN_3S(24))
__FTLN_E2(pminnm, f32, __FTLN_U | __FTLN_A | __FTLN_3S(24)) __FTLN_ONLYQ2(pminnm, f64, __FTLN_U | __FTLN_A | __FTLN_Ef64 | __FTLN_3S(24))
#define __FTLN_PADDL(n, s, e)                                                                                  \
  __FTLN_1(vpaddl_##s, __ftl_dw##s, __ftl_d##s, __FTLN_2M(2) | __FTLN_E##s | __FTLN_DD)                        \
  __FTLN_1(vpaddlq_##s, __ftl_qw##s, __ftl_q##s, __FTLN_2M(2) | __FTLN_E##s | __FTLN_Q)                        \
  __FTLN_2(vpadal_##s, __ftl_dw##s, __ftl_dw##s, __ftl_d##s, __FTLN_2M(6) | __FTLN_E##s | __FTLN_DDD | __FTLN_TIED) \
  __FTLN_2(vpadalq_##s, __ftl_qw##s, __ftl_qw##s, __ftl_q##s, __FTLN_2M(6) | __FTLN_E##s | __FTLN_Q | __FTLN_TIED)
__FTLN_FOR_6(__FTLN_PADDL, , )
// The scalar in the low bits of a vector: __ftl_nlow<s>(d) for the first element of 8 bytes.
#define __FTLN_FIRST(s, R, e) inline __ftl_e##s __ftl_nlow##s(__ftl_d##s a) { R r; __builtin_ftl_va1((e) | __FTLN_a(1), &r, &a); return (__ftl_e##s)r; }
__FTLN_FIRST(s8, int, 0x0E012C00L | __FTLN_r(3)) __FTLN_FIRST(s16, int, 0x0E022C00L | __FTLN_r(3)) __FTLN_FIRST(s32, int, 0x0E043C00L | __FTLN_r(3))
__FTLN_FIRST(u8, unsigned, 0x0E013C00L | __FTLN_r(3)) __FTLN_FIRST(u16, unsigned, 0x0E023C00L | __FTLN_r(3)) __FTLN_FIRST(u32, unsigned, 0x0E043C00L | __FTLN_r(3))
__FTLN_FIRST(s64, long, 0x4E083C00L | __FTLN_r(4)) __FTLN_FIRST(u64, long, 0x4E083C00L | __FTLN_r(4))
__FTLN_FIRST(f32, float, __FTLN_LOW | __FTLN_r(2)) __FTLN_FIRST(f64, double, __FTLN_LOW | __FTLN_r(1))
#define __FTLN_ACROSS1(name, T, A, s, e) inline __ftl_e##s name(A a) { __ftl_d##s r; __builtin_ftl_va1(e, &r, &a); return __ftl_nlow##s(r); }
#define __FTLN_ACROSS(n, s, e)                                                                                 \
  __FTLN_ACROSS1(v##n##_##s, , __ftl_d##s, s, (e) | __FTLN_DD) __FTLN_ACROSS1(v##n##q_##s, , __ftl_q##s, s, (e) | __FTLN_Q | __FTLN_r(1))
#define __FTLN_ACROSS4(n, u, e)                                                                                \
  __FTLN_ACROSS(n, u##8, (e) | __FTLN_E##u##8) __FTLN_ACROSS(n, u##16, (e) | __FTLN_E##u##16)                  \
  __FTLN_ACROSS1(v##n##q_##u##32, , __ftl_q##u##32, u##32, (e) | __FTLN_E##u##32 | __FTLN_Q | __FTLN_r(1))
__FTLN_ACROSS4(maxv, s, __FTLN_AL(10)) __FTLN_ACROSS4(maxv, u, __FTLN_AL(10)) __FTLN_ACROSS4(minv, s, __FTLN_AL(26)) __FTLN_ACROSS4(minv, u, __FTLN_AL(26))
#define __FTLN_ADDV(s) __FTLN_ACROSS(addv, s, __FTLN_AL(27) | __FTLN_Z##s)
__FTLN_ADDV(s8) __FTLN_ADDV(s16) __FTLN_ADDV(u8) __FTLN_ADDV(u16)
__FTLN_ACROSS1(vaddvq_s32, , int32x4_t, s32, __FTLN_AL(27) | __FTLN_Zs32 | __FTLN_Q | __FTLN_r(1))
__FTLN_ACROSS1(vaddvq_u32, , uint32x4_t, u32, __FTLN_AL(27) | __FTLN_Zs32 | __FTLN_Q | __FTLN_r(1))
// ADDP and its like on one register twice give the pairwise result; the scalar forms take the pair of a whole vector.
#define __FTLN_PAIR2(n, p, s) inline __ftl_e##s v##n##_##s(__ftl_d##s a) { return __ftl_nlow##s(v##p##_##s(a, a)); }
#define __FTLN_PAIR2_3(s) __FTLN_PAIR2(addv, padd, s) __FTLN_PAIR2(maxv, pmax, s) __FTLN_PAIR2(minv, pmin, s)
__FTLN_PAIR2_3(s32) __FTLN_PAIR2_3(u32) __FTLN_PAIR2_3(f32) __FTLN_PAIR2(maxnmv, pmaxnm, f32) __FTLN_PAIR2(minnmv, pminnm, f32)
#define __FTLN_PAIRD(name, s, e) __FTLN_ACROSS1(name, , __ftl_q##s, s, (e) | __FTLN_r(1))
__FTLN_PAIRD(vaddvq_s64, s64, 0x5EF1B800L) __FTLN_PAIRD(vaddvq_u64, u64, 0x5EF1B800L) __FTLN_PAIRD(vaddvq_f64, f64, 0x7E70D800L)
__FTLN_PAIRD(vpaddd_s64, s64, 0x5EF1B800L) __FTLN_PAIRD(vpaddd_u64, u64, 0x5EF1B800L) __FTLN_PAIRD(vpaddd_f64, f64, 0x7E70D800L)
__FTLN_PAIRD(vmaxvq_f64, f64, 0x7E70F800L) __FTLN_PAIRD(vminvq_f64, f64, 0x7EF0F800L)
__FTLN_PAIRD(vmaxnmvq_f64, f64, 0x7E70C800L) __FTLN_PAIRD(vminnmvq_f64, f64, 0x7EF0C800L)
inline float vpadds_f32(float32x2_t a) { return vaddv_f32(a); }
__FTLN_PAIRD(vmaxvq_f32, f32, __FTLN_Q | __FTLN_U | __FTLN_AL(15)) __FTLN_PAIRD(vminvq_f32, f32, __FTLN_Q | __FTLN_U | __FTLN_A | __FTLN_AL(15))
__FTLN_PAIRD(vmaxnmvq_f32, f32, __FTLN_Q | __FTLN_U | __FTLN_AL(12)) __FTLN_PAIRD(vminnmvq_f32, f32, __FTLN_Q | __FTLN_U | __FTLN_A | __FTLN_AL(12))
inline float vaddvq_f32(float32x4_t a) { a = vpaddq_f32(a, a); a = vpaddq_f32(a, a); float r; __builtin_ftl_va1(__FTLN_LOW | __FTLN_r(2), &r, &a); return r; }
#define __FTLN_ADDLV(n, s, e)                                                                                  \
  inline __ftl_ew##s vaddlv_##s(__ftl_d##s a) { __ftl_dw##s r; __builtin_ftl_va1(__FTLN_AL(3) | __FTLN_E##s | __FTLN_DD, &r, &a); return __ftl_nloww##s(r); } \
  inline __ftl_ew##s vaddlvq_##s(__ftl_q##s a) { __ftl_dw##s r; __builtin_ftl_va1(__FTLN_AL(3) | __FTLN_E##s | __FTLN_Q | __FTLN_r(1), &r, &a); return __ftl_nloww##s(r); }
#define __ftl_nlowws8 __ftl_nlows16
#define __ftl_nlowws16 __ftl_nlows32
#define __ftl_nlowws32 __ftl_nlows64
#define __ftl_nlowwu8 __ftl_nlowu16
#define __ftl_nlowwu16 __ftl_nlowu32
#define __ftl_nlowwu32 __ftl_nlowu64
__FTLN_ADDLV(, s8, ) __FTLN_ADDLV(, s16, ) __FTLN_ADDLV(, u8, ) __FTLN_ADDLV(, u16, )
inline int64_t vaddlvq_s32(int32x4_t a) { int64x1_t r; __builtin_ftl_va1(__FTLN_AL(3) | __FTLN_Es32 | __FTLN_Q | __FTLN_r(1), &r, &a); return __ftl_nlows64(r); }
inline uint64_t vaddlvq_u32(uint32x4_t a) { uint64x1_t r; __builtin_ftl_va1(__FTLN_AL(3) | __FTLN_Eu32 | __FTLN_Q | __FTLN_r(1), &r, &a); return __ftl_nlowu64(r); }
inline int64_t vaddlv_s32(int32x2_t a) { return __ftl_nlows64(vpaddl_s32(a)); }
inline uint64_t vaddlv_u32(uint32x2_t a) { return __ftl_nlowu64(vpaddl_u32(a)); }
// Copies: all elements from one value, halves, and a vector as another type.
#define __FTLN_DUP(s, T, e)                                                                                    \
  inline __ftl_d##s vdup_n_##s(__ftl_e##s x) { __ftl_d##s r; T a = (T)x; __builtin_ftl_va1((e) | __FTLN_K##s | __FTLN_r(1), &r, &a); return r; } \
  inline __ftl_q##s vdupq_n_##s(__ftl_e##s x) { __ftl_q##s r; T a = (T)x; __builtin_ftl_va1((e) | __FTLN_Q, &r, &a); return r; } \
  inline __ftl_d##s vmov_n_##s(__ftl_e##s x) { return vdup_n_##s(x); }                                         \
  inline __ftl_q##s vmovq_n_##s(__ftl_e##s x) { return vdupq_n_##s(x); }
__FTLN_DUP(s8, int, 0x0E010C00L | __FTLN_a(3)) __FTLN_DUP(s16, int, 0x0E020C00L | __FTLN_a(3)) __FTLN_DUP(s32, int, 0x0E040C00L | __FTLN_a(3))
__FTLN_DUP(u8, unsigned, 0x0E010C00L | __FTLN_a(3)) __FTLN_DUP(u16, unsigned, 0x0E020C00L | __FTLN_a(3)) __FTLN_DUP(u32, unsigned, 0x0E040C00L | __FTLN_a(3))
__FTLN_DUP(p8, unsigned, 0x0E010C00L | __FTLN_a(3)) __FTLN_DUP(p16, unsigned, 0x0E020C00L | __FTLN_a(3))
__FTLN_DUP(s64, long, 0x0E080C00L | __FTLN_a(4)) __FTLN_DUP(u64, long, 0x0E080C00L | __FTLN_a(4)) __FTLN_DUP(p64, long, 0x0E080C00L | __FTLN_a(4))
__FTLN_DUP(f32, float, 0x0E040400L | __FTLN_a(2)) __FTLN_DUP(f64, double, 0x0E080400L | __FTLN_a(1))
#define __FTLN_PERM(n, s, e) __FTLN_T2(n, s, (e) | __FTLN_Z##s)
#define __FTLN_HALVES(s)                                                                                       \
  __FTLN_1(vget_low_##s, __ftl_d##s, __ftl_q##s, __FTLN_LOW | __FTLN_r(1))                                     \
  __FTLN_1(vget_high_##s, __ftl_d##s, __ftl_q##s, 0x5E180400L | __FTLN_r(1))                                   \
  __FTLN_2(vcombine_##s, __ftl_q##s, __ftl_d##s, __ftl_d##s, 0x6E180400L | __FTLN_a(1) | __FTLN_b(1) | __FTLN_TIED) \
  inline __ftl_d##s vcreate_##s(uint64_t x) { __ftl_d##s r; memcpy(&r, &x, 8); return r; }
#define __FTLN_EACH(M) M(s8) M(s16) M(s32) M(s64) M(u8) M(u16) M(u32) M(u64) M(f16) M(f32) M(f64) M(p8) M(p16) M(p64)
__FTLN_EACH(__FTLN_HALVES)
#define __FTLN_AS(t, s)                                                                                        \
  __FTLN_1(vreinterpret_##t##_##s, __ftl_d##t, __ftl_d##s, __FTLN_DD) __FTLN_1(vreinterpretq_##t##_##s, __ftl_q##t, __ftl_q##s, 0L)
#define __FTLN_ASA(s) __FTLN_AS(s16, s) __FTLN_AS(s32, s) __FTLN_AS(s64, s) __FTLN_AS(u16, s) __FTLN_AS(u32, s) __FTLN_AS(u64, s)
#define __FTLN_ASB(s) __FTLN_AS(s8, s) __FTLN_AS(u8, s) __FTLN_AS(f32, s) __FTLN_AS(p8, s)
#define __FTLN_ASC(s) __FTLN_AS(p16, s) __FTLN_AS(p64, s) __FTLN_AS(f16, s) __FTLN_AS(f64, s)
__FTLN_ASA(s8) __FTLN_AS(u8, s8) __FTLN_AS(f32, s8) __FTLN_AS(p8, s8) __FTLN_ASC(s8)
__FTLN_ASA(u8) __FTLN_AS(s8, u8) __FTLN_AS(f32, u8) __FTLN_AS(p8, u8) __FTLN_ASC(u8)
__FTLN_ASA(p8) __FTLN_AS(s8, p8) __FTLN_AS(u8, p8) __FTLN_AS(f32, p8) __FTLN_ASC(p8)
__FTLN_ASA(f32) __FTLN_AS(s8, f32) __FTLN_AS(u8, f32) __FTLN_AS(p8, f32) __FTLN_ASC(f32)
__FTLN_ASB(s16) __FTLN_AS(s32, s16) __FTLN_AS(s64, s16) __FTLN_AS(u16, s16) __FTLN_AS(u32, s16) __FTLN_AS(u64, s16) __FTLN_ASC(s16)
__FTLN_ASB(s32) __FTLN_AS(s16, s32) __FTLN_AS(s64, s32) __FTLN_AS(u16, s32) __FTLN_AS(u32, s32) __FTLN_AS(u64, s32) __FTLN_ASC(s32)
__FTLN_ASB(s64) __FTLN_AS(s16, s64) __FTLN_AS(s32, s64) __FTLN_AS(u16, s64) __FTLN_AS(u32, s64) __FTLN_AS(u64, s64) __FTLN_ASC(s64)
__FTLN_ASB(u16) __FTLN_AS(s16, u16) __FTLN_AS(s32, u16) __FTLN_AS(s64, u16) __FTLN_AS(u32, u16) __FTLN_AS(u64, u16) __FTLN_ASC(u16)
__FTLN_ASB(u32) __FTLN_AS(s16, u32) __FTLN_AS(s32, u32) __FTLN_AS(s64, u32) __FTLN_AS(u16, u32) __FTLN_AS(u64, u32) __FTLN_ASC(u32)
__FTLN_ASB(u64) __FTLN_AS(s16, u64) __FTLN_AS(s32, u64) __FTLN_AS(s64, u64) __FTLN_AS(u16, u64) __FTLN_AS(u32, u64) __FTLN_ASC(u64)
__FTLN_ASA(p16) __FTLN_ASB(p16) __FTLN_AS(p64, p16) __FTLN_AS(f16, p16) __FTLN_AS(f64, p16)
__FTLN_ASA(p64) __FTLN_ASB(p64) __FTLN_AS(p16, p64) __FTLN_AS(f16, p64) __FTLN_AS(f64, p64)
__FTLN_ASA(f16) __FTLN_ASB(f16) __FTLN_AS(p16, f16) __FTLN_AS(p64, f16) __FTLN_AS(f64, f16)
__FTLN_ASA(f64) __FTLN_ASB(f64) __FTLN_AS(p16, f64) __FTLN_AS(p64, f64) __FTLN_AS(f16, f64)
inline uint16_t __ftl_nbits(float16_t x) { uint16_t r; memcpy(&r, &x, 2); return r; }
inline float16_t __ftl_nhalf(uint16_t x) { float16_t r; memcpy(&r, &x, 2); return r; }
inline float16x4_t vdup_n_f16(float16_t x) { return vreinterpret_f16_u16(vdup_n_u16(__ftl_nbits(x))); }
inline float16x8_t vdupq_n_f16(float16_t x) { return vreinterpretq_f16_u16(vdupq_n_u16(__ftl_nbits(x))); }
inline float16x4_t vmov_n_f16(float16_t x) { return vdup_n_f16(x); }
inline float16x8_t vmovq_n_f16(float16_t x) { return vdupq_n_f16(x); }
// Interleaving. The 64-bit elements only have the forms for whole vectors.
#define __FTLN_PERMS(M, s)                                                                                     \
  M(uzp1, s, __FTLN_PM(1)) M(trn1, s, __FTLN_PM(2)) M(zip1, s, __FTLN_PM(3)) M(uzp2, s, __FTLN_PM(5))          \
  M(trn2, s, __FTLN_PM(6)) M(zip2, s, __FTLN_PM(7))
#define __FTLN_PERMQ(n, s, e) __FTLN_2(v##n##q_##s, __ftl_q##s, __ftl_q##s, __ftl_q##s, (e) | __FTLN_Z##s | __FTLN_Q)
#define __FTLN_PERM2(n, s)                                                                                     \
  inline __ftl_d2##s v##n##_##s(__ftl_d##s a, __ftl_d##s b) { __ftl_d2##s r; r.val[0] = v##n##1_##s(a, b); r.val[1] = v##n##2_##s(a, b); return r; } \
  inline __ftl_q2##s v##n##q_##s(__ftl_q##s a, __ftl_q##s b) { __ftl_q2##s r; r.val[0] = v##n##1q_##s(a, b); r.val[1] = v##n##2q_##s(a, b); return r; }
#define __FTLN_PERMALL(s) __FTLN_PERMS(__FTLN_PERM, s) __FTLN_PERM2(zip, s) __FTLN_PERM2(uzp, s) __FTLN_PERM2(trn, s)
__FTLN_PERMALL(s8) __FTLN_PERMALL(s16) __FTLN_PERMALL(s32) __FTLN_PERMALL(u8) __FTLN_PERMALL(u16) __FTLN_PERMALL(u32)
__FTLN_PERMALL(f16) __FTLN_PERMALL(f32) __FTLN_PERMALL(p8) __FTLN_PERMALL(p16)
__FTLN_PERMS(__FTLN_PERMQ, s64) __FTLN_PERMS(__FTLN_PERMQ, u64) __FTLN_PERMS(__FTLN_PERMQ, f64) __FTLN_PERMS(__FTLN_PERMQ, p64)
// Tables. An index past the end gives zero, or keeps the element in the forms that extend a vector.
#define __FTLN_TBL(s)                                                                                          \
  __FTLN_2(vqtbl1_##s, __ftl_d##s, __ftl_q##s, uint8x8_t, 0x0E000000L | __FTLN_r(1) | __FTLN_b(1))             \
  __FTLN_2(vqtbl1q_##s, __ftl_q##s, __ftl_q##s, uint8x16_t, 0x4E000000L)                                       \
  __FTLN_3(__ftl_ntbl2_##s, __ftl_d##s, __ftl_q##s, __ftl_q##s, uint8x8_t, 0x0E002000L | __FTLN_r(1) | __FTLN_c(1) | __FTLN_PAIR) \
  __FTLN_3(__ftl_ntbl2q_##s, __ftl_q##s, __ftl_q##s, __ftl_q##s, uint8x16_t, 0x4E002000L | __FTLN_PAIR)        \
  __FTLN_3(vqtbx1_##s, __ftl_d##s, __ftl_d##s, __ftl_q##s, uint8x8_t, 0x0E001000L | __FTLN_DD | __FTLN_a(1) | __FTLN_c(1) | __FTLN_TIED) \
  __FTLN_3(vqtbx1q_##s, __ftl_q##s, __ftl_q##s, __ftl_q##s, uint8x16_t, 0x4E001000L | __FTLN_TIED)             \
  __FTLN_TBLN(s, , __ftl_d##s, uint8x8_t) __FTLN_TBLN(s, q, __ftl_q##s, uint8x16_t)                            \
  inline __ftl_d##s vtbl1_##s(__ftl_d##s t, __ftl_dt##s i) { return vqtbl1_##s(vcombine_##s(t, vdup_n_##s(0)), (uint8x8_t)i); } \
  inline __ftl_d##s vtbl2_##s(__ftl_d2##s t, __ftl_dt##s i) { return vqtbl1_##s(vcombine_##s(t.val[0], t.val[1]), (uint8x8_t)i); } \
  inline __ftl_d##s vtbl3_##s(__ftl_d3##s t, __ftl_dt##s i) { return __ftl_ntbl2_##s(vcombine_##s(t.val[0], t.val[1]), vcombine_##s(t.val[2], vdup_n_##s(0)), (uint8x8_t)i); } \
  inline __ftl_d##s vtbl4_##s(__ftl_d4##s t, __ftl_dt##s i) { return __ftl_ntbl2_##s(vcombine_##s(t.val[0], t.val[1]), vcombine_##s(t.val[2], t.val[3]), (uint8x8_t)i); } \
  __FTLN_TBX(s, 1, __ftl_d##s, 8) __FTLN_TBX(s, 2, __ftl_d2##s, 16) __FTLN_TBX(s, 3, __ftl_d3##s, 24) __FTLN_TBX(s, 4, __ftl_d4##s, 32)
#define __FTLN_TBX(s, n, T, k)                                                                                 \
  inline __ftl_d##s vtbx##n##_##s(__ftl_d##s a, T t, __ftl_dt##s i) { return vbsl_##s(vclt_u8((uint8x8_t)i, vdup_n_u8(k)), vtbl##n##_##s(t, i), a); }
#define __FTLN_TBLN(s, q, V, I)                                                                                \
  inline V vqtbl2##q##_##s(__ftl_q2##s t, I i) { return __ftl_ntbl2##q##_##s(t.val[0], t.val[1], i); }         \
  inline V vqtbl3##q##_##s(__ftl_q3##s t, I i) { return (V)vorr##q##_u8((I)__ftl_ntbl2##q##_##s(t.val[0], t.val[1], i), (I)vqtbl1##q##_##s(t.val[2], vsub##q##_u8(i, vdup##q##_n_u8(32)))); } \
  inline V vqtbl4##q##_##s(__ftl_q4##s t, I i) { return (V)vorr##q##_u8((I)__ftl_ntbl2##q##_##s(t.val[0], t.val[1], i), (I)__ftl_ntbl2##q##_##s(t.val[2], t.val[3], vsub##q##_u8(i, vdup##q##_n_u8(32)))); } \
  inline V vqtbx2##q##_##s(V a, __ftl_q2##s t, I i) { return vbsl##q##_##s(vclt##q##_u8(i, vdup##q##_n_u8(32)), vqtbl2##q##_##s(t, i), a); } \
  inline V vqtbx3##q##_##s(V a, __ftl_q3##s t, I i) { return vbsl##q##_##s(vclt##q##_u8(i, vdup##q##_n_u8(48)), vqtbl3##q##_##s(t, i), a); } \
  inline V vqtbx4##q##_##s(V a, __ftl_q4##s t, I i) { return vbsl##q##_##s(vclt##q##_u8(i, vdup##q##_n_u8(64)), vqtbl4##q##_##s(t, i), a); }
typedef uint8x8_t __ftl_dtu8, __ftl_dtp8;
typedef int8x8_t __ftl_dts8;
__FTLN_TBL(u8) __FTLN_TBL(s8) __FTLN_TBL(p8)
// The forms on one element (l: b, h, s or d by its size) work on the first element of a short vector.
#define __FTLN_SC1(n, s, l) inline __ftl_e##s v##n##l##_##s(__ftl_e##s a) { return __ftl_nlow##s(v##n##_##s(vdup_n_##s(a))); }
#define __FTLN_SC2(n, s, l) inline __ftl_e##s v##n##l##_##s(__ftl_e##s a, __ftl_e##s b) { return __ftl_nlow##s(v##n##_##s(vdup_n_##s(a), vdup_n_##s(b))); }
#define __FTLN_SCS(n, s, t, l) inline __ftl_e##s v##n##l##_##s(__ftl_e##s a, __ftl_e##t b) { return __ftl_nlow##s(v##n##_##s(vdup_n_##s(a), vdup_n_##t(b))); }
#define __FTLN_SCM(n, s, t, l) inline __ftl_e##t v##n##l##_##s(__ftl_e##s a, __ftl_e##s b) { return __ftl_nlow##t(v##n##_##s(vdup_n_##s(a), vdup_n_##s(b))); }
#define __FTLN_SCZ(n, s, t, l) inline __ftl_e##t v##n##l##_##s(__ftl_e##s a) { return __ftl_nlow##t(v##n##_##s(vdup_n_##s(a))); }
#define __FTLN_SCN(n, s, t, l) inline __ftl_e##t v##n##l##_##s(__ftl_e##s a) { return __ftl_nlow##t(v##n##_##s(vdupq_n_##s(a))); }
#define __FTLN_SCC(n, t, s, l) inline __ftl_e##t v##n##l##_##t##_##s(__ftl_e##s a) { return __ftl_nlow##t(v##n##_##t##_##s(vdup_n_##s(a))); }
#define __FTLN_SCINT(M, n) M(n, s8, b) M(n, s16, h) M(n, s32, s) M(n, s64, d)
#define __FTLN_SCALL(M, n) __FTLN_SCINT(M, n) M(n, u8, b) M(n, u16, h) M(n, u32, s) M(n, u64, d)
#define __FTLN_SCFP(M, n) M(n, f32, s) M(n, f64, d)
#define __FTLN_SCSH(n)                                                                                         \
  __FTLN_SCS(n, s8, s8, b) __FTLN_SCS(n, s16, s16, h) __FTLN_SCS(n, s32, s32, s) __FTLN_SCS(n, s64, s64, d)    \
  __FTLN_SCS(n, u8, s8, b) __FTLN_SCS(n, u16, s16, h) __FTLN_SCS(n, u32, s32, s) __FTLN_SCS(n, u64, s64, d)
#define __FTLN_SCCMP(n)                                                                                        \
  __FTLN_SCM(n, s64, u64, d) __FTLN_SCM(n, u64, u64, d) __FTLN_SCM(n, f32, u32, s) __FTLN_SCM(n, f64, u64, d)
__FTLN_SCALL(__FTLN_SC2, qadd) __FTLN_SCALL(__FTLN_SC2, qsub) __FTLN_SCSH(qshl) __FTLN_SCSH(qrshl)
__FTLN_SCS(shl, s64, s64, d) __FTLN_SCS(shl, u64, s64, d) __FTLN_SCS(rshl, s64, s64, d) __FTLN_SCS(rshl, u64, s64, d)
__FTLN_SCS(uqadd, s8, u8, b) __FTLN_SCS(uqadd, s16, u16, h) __FTLN_SCS(uqadd, s32, u32, s) __FTLN_SCS(uqadd, s64, u64, d)
__FTLN_SCS(sqadd, u8, s8, b) __FTLN_SCS(sqadd, u16, s16, h) __FTLN_SCS(sqadd, u32, s32, s) __FTLN_SCS(sqadd, u64, s64, d)
__FTLN_SC2(add, s64, d) __FTLN_SC2(add, u64, d) __FTLN_SC2(sub, s64, d) __FTLN_SC2(sub, u64, d) __FTLN_SC1(abs, s64, d) __FTLN_SC1(neg, s64, d)
__FTLN_SCINT(__FTLN_SC1, qabs) __FTLN_SCINT(__FTLN_SC1, qneg)
__FTLN_SC2(qdmulh, s16, h) __FTLN_SC2(qdmulh, s32, s) __FTLN_SC2(qrdmulh, s16, h) __FTLN_SC2(qrdmulh, s32, s)
__FTLN_SCFP(__FTLN_SC2, abd) __FTLN_SCFP(__FTLN_SC2, mulx) __FTLN_SCFP(__FTLN_SC2, recps) __FTLN_SCFP(__FTLN_SC2, rsqrts)
__FTLN_SCFP(__FTLN_SC1, recpe) __FTLN_SCFP(__FTLN_SC1, rsqrte) __FTLN_SC1(rndn, f32, s)
__FTLN_SCCMP(ceq) __FTLN_SCCMP(cgt) __FTLN_SCCMP(cge) __FTLN_SCCMP(clt) __FTLN_SCCMP(cle)
__FTLN_SCM(tst, s64, u64, d) __FTLN_SCM(tst, u64, u64, d) __FTLN_SCM(cagt, f32, u32, s) __FTLN_SCM(cagt, f64, u64, d)
__FTLN_SCM(cage, f32, u32, s) __FTLN_SCM(cage, f64, u64, d) __FTLN_SCM(calt, f32, u32, s) __FTLN_SCM(calt, f64, u64, d)
__FTLN_SCM(cale, f32, u32, s) __FTLN_SCM(cale, f64, u64, d)
#define __FTLN_SCZ0(n, s, t, l) inline __ftl_e##t v##n##z##l##_##s(__ftl_e##s a) { return __ftl_nlow##t(v##n##z_##s(vdup_n_##s(a))); }
#define __FTLN_SCZ3(n) __FTLN_SCZ0(n, s64, u64, d) __FTLN_SCZ0(n, f32, u32, s) __FTLN_SCZ0(n, f64, u64, d)
__FTLN_SCZ3(ceq) __FTLN_SCZ0(ceq, u64, u64, d) __FTLN_SCZ3(cgt) __FTLN_SCZ3(cge) __FTLN_SCZ3(clt) __FTLN_SCZ3(cle)
__FTLN_SCN(qmovn, s16, s8, h) __FTLN_SCN(qmovn, s32, s16, s) __FTLN_SCN(qmovn, s64, s32, d) __FTLN_SCN(qmovn, u16, u8, h)
__FTLN_SCN(qmovn, u32, u16, s) __FTLN_SCN(qmovn, u64, u32, d) __FTLN_SCN(qmovun, s16, u8, h) __FTLN_SCN(qmovun, s32, u16, s)
__FTLN_SCN(qmovun, s64, u32, d)
#define __FTLN_SCCVT(n) __FTLN_SCC(n, s32, f32, s) __FTLN_SCC(n, u32, f32, s) __FTLN_SCC(n, s64, f64, d) __FTLN_SCC(n, u64, f64, d)
__FTLN_SCCVT(cvt) __FTLN_SCCVT(cvtn) __FTLN_SCCVT(cvtm) __FTLN_SCCVT(cvtp) __FTLN_SCCVT(cvta)
__FTLN_SCC(cvt, f32, s32, s) __FTLN_SCC(cvt, f32, u32, s) __FTLN_SCC(cvt, f64, s64, d) __FTLN_SCC(cvt, f64, u64, d)
#define __FTLN_PADDX(s, u) inline __ftl_d##s vadd_##s(__ftl_d##s a, __ftl_d##s b) { return veor_##u(a, b); } inline __ftl_q##s vaddq_##s(__ftl_q##s a, __ftl_q##s b) { return veorq_##u(a, b); }
__FTLN_PADDX(p8, u8) __FTLN_PADDX(p16, u16) __FTLN_PADDX(p64, u64) __FTLN_ZCMP(tst, p16, __FTLN_3S(17))
// Products with one value for all elements.
#define __FTLN_N2(n, s) inline __ftl_d##s v##n##_n_##s(__ftl_d##s a, __ftl_e##s b) { return v##n##_##s(a, vdup_n_##s(b)); } inline __ftl_q##s v##n##q_n_##s(__ftl_q##s a, __ftl_e##s b) { return v##n##q_##s(a, vdupq_n_##s(b)); }
#define __FTLN_N3(n, s) inline __ftl_d##s v##n##_n_##s(__ftl_d##s a, __ftl_d##s b, __ftl_e##s c) { return v##n##_##s(a, b, vdup_n_##s(c)); } inline __ftl_q##s v##n##q_n_##s(__ftl_q##s a, __ftl_q##s b, __ftl_e##s c) { return v##n##q_##s(a, b, vdupq_n_##s(c)); }
#define __FTLN_NL2(n, s) inline __ftl_qw##s v##n##_n_##s(__ftl_d##s a, __ftl_e##s b) { return v##n##_##s(a, vdup_n_##s(b)); } inline __ftl_qw##s v##n##_high_n_##s(__ftl_q##s a, __ftl_e##s b) { return v##n##_high_##s(a, vdupq_n_##s(b)); }
#define __FTLN_NL3(n, s) inline __ftl_qw##s v##n##_n_##s(__ftl_qw##s a, __ftl_d##s b, __ftl_e##s c) { return v##n##_##s(a, b, vdup_n_##s(c)); } inline __ftl_qw##s v##n##_high_n_##s(__ftl_qw##s a, __ftl_q##s b, __ftl_e##s c) { return v##n##_high_##s(a, b, vdupq_n_##s(c)); }
#define __FTLN_N16(M, n) M(n, s16) M(n, s32)
#define __FTLN_N4(M, n) M(n, s16) M(n, s32) M(n, u16) M(n, u32)
__FTLN_N4(__FTLN_N2, mul) __FTLN_N2(mul, f32) __FTLN_N2(mul, f64) __FTLN_N16(__FTLN_N2, qdmulh) __FTLN_N16(__FTLN_N2, qrdmulh)
__FTLN_N4(__FTLN_N3, mla) __FTLN_N4(__FTLN_N3, mls) __FTLN_N3(mla, f32) __FTLN_N3(mls, f32)
__FTLN_N3(fma, f32) __FTLN_N3(fma, f64) __FTLN_N3(fms, f32) __FTLN_N3(fms, f64)
__FTLN_N4(__FTLN_NL2, mull) __FTLN_N16(__FTLN_NL2, qdmull) __FTLN_N4(__FTLN_NL3, mlal) __FTLN_N4(__FTLN_NL3, mlsl)
__FTLN_N16(__FTLN_NL3, qdmlal) __FTLN_N16(__FTLN_NL3, qdmlsl)
// vld1 and vst1 are plain loads and stores of any alignment (no instruction word: a copy).
// Memory. LD3, LD4, ST3 and ST4 are one instruction; the others are loads and stores of whole vectors.
#define __FTLN_LD3(k) (0x0C404000L | __FTLN_LIST(3) | __FTLN_NTH(k))
#define __FTLN_LD4(k) (0x0C400000L | __FTLN_LIST(4) | __FTLN_NTH(k))
#define __FTLN_Ms8 0L
#define __FTLN_Ms16 (1L << 10)
#define __FTLN_Ms32 (2L << 10)
#define __FTLN_Ms64 (3L << 10)
#define __FTLN_Mu8 0L
#define __FTLN_Mu16 (1L << 10)
#define __FTLN_Mu32 (2L << 10)
#define __FTLN_Mu64 (3L << 10)
#define __FTLN_Mp8 0L
#define __FTLN_Mp16 (1L << 10)
#define __FTLN_Mp64 (3L << 10)
#define __FTLN_Mf16 (1L << 10)
#define __FTLN_Mf32 (2L << 10)
#define __FTLN_Mf64 (3L << 10)
#define __FTLN_RESd __FTLN_r(1)
#define __FTLN_RESq __FTLN_Q
// k: d or q, w: the infix of the name, B: bytes.
#define __FTLN_MEM(s, k, w, B)                                                                                 \
  inline __ftl_##k##s vld1##w##_##s(const __ftl_e##s* p) { __ftl_##k##s r; __builtin_ftl_va1(__FTLN_COPY##k, &r, p); return r; } \
  inline void vst1##w##_##s(__ftl_e##s* p, __ftl_##k##s a) { __builtin_ftl_va1(__FTLN_COPY##k, p, &a); }       \
  inline __ftl_##k##s vld1##w##_dup_##s(const __ftl_e##s* p) { __ftl_##k##s r; __builtin_ftl_vald(0x0D40C000L | __FTLN_M##s | __FTLN_RES##k, &r, p); return r; } \
  inline __ftl_##k##2##s vld1##w##_##s##_x2(const __ftl_e##s* p) { __ftl_##k##2##s r; r.val[0] = vld1##w##_##s(p); r.val[1] = vld1##w##_##s(p + B / sizeof(*p)); return r; } \
  inline __ftl_##k##3##s vld1##w##_##s##_x3(const __ftl_e##s* p) { __ftl_##k##3##s r; for (int i = 0; i < 3; ++i) r.val[i] = vld1##w##_##s(p + i * (B / sizeof(*p))); return r; } \
  inline __ftl_##k##4##s vld1##w##_##s##_x4(const __ftl_e##s* p) { __ftl_##k##4##s r; for (int i = 0; i < 4; ++i) r.val[i] = vld1##w##_##s(p + i * (B / sizeof(*p))); return r; } \
  inline void vst1##w##_##s##_x2(__ftl_e##s* p, __ftl_##k##2##s a) { vst1##w##_##s(p, a.val[0]); vst1##w##_##s(p + B / sizeof(*p), a.val[1]); } \
  inline void vst1##w##_##s##_x3(__ftl_e##s* p, __ftl_##k##3##s a) { for (int i = 0; i < 3; ++i) vst1##w##_##s(p + i * (B / sizeof(*p)), a.val[i]); } \
  inline void vst1##w##_##s##_x4(__ftl_e##s* p, __ftl_##k##4##s a) { for (int i = 0; i < 4; ++i) vst1##w##_##s(p + i * (B / sizeof(*p)), a.val[i]); } \
  __FTLN_LDR(s, k, w, 2, 0x0D60C000L) __FTLN_LDR(s, k, w, 3, 0x0D40E000L) __FTLN_LDR(s, k, w, 4, 0x0D60E000L)
#define __FTLN_LDK(s, k, n, e, i) __builtin_ftl_vald((e) | __FTLN_M##s | __FTLN_RES##k | __FTLN_LIST(n) | __FTLN_NTH(i), &r.val[i], p)
#define __FTLN_LDR(s, k, w, n, e)                                                                              \
  inline __ftl_##k##n##s vld##n##w##_dup_##s(const __ftl_e##s* p) { __ftl_##k##n##s r; __FTLN_LDALL##n(s, k, e) return r; }
#define __FTLN_LDALL2(s, k, e) __FTLN_LDK(s, k, 2, e, 0); __FTLN_LDK(s, k, 2, e, 1);
#define __FTLN_LDALL3(s, k, e) __FTLN_LDK(s, k, 3, e, 0); __FTLN_LDK(s, k, 3, e, 1); __FTLN_LDK(s, k, 3, e, 2);
#define __FTLN_LDALL4(s, k, e) __FTLN_LDK(s, k, 4, e, 0); __FTLN_LDK(s, k, 4, e, 1); __FTLN_LDK(s, k, 4, e, 2); __FTLN_LDK(s, k, 4, e, 3);
#define __FTLN_COPYd __FTLN_DD
#define __FTLN_COPYq 0L
#define __FTLN_MEMN(s, k, w, B)                                                                                \
  inline __ftl_##k##2##s vld2##w##_##s(const __ftl_e##s* p) { __ftl_##k##2##s t = vld1##w##_##s##_x2(p); return vuzp##w##_##s(t.val[0], t.val[1]); } \
  inline void vst2##w##_##s(__ftl_e##s* p, __ftl_##k##2##s a) { vst1##w##_##s##_x2(p, vzip##w##_##s(a.val[0], a.val[1])); } \
  __FTLN_MEM34(s, k, w)
#define __FTLN_MEM34(s, k, w)                                                                                  \
  inline __ftl_##k##3##s vld3##w##_##s(const __ftl_e##s* p) { __ftl_##k##3##s r; __FTLN_LDALL3(s, k, 0x0C404000L) return r; } \
  inline __ftl_##k##4##s vld4##w##_##s(const __ftl_e##s* p) { __ftl_##k##4##s r; __FTLN_LDALL4(s, k, 0x0C400000L) return r; } \
  inline void vst3##w##_##s(__ftl_e##s* p, __ftl_##k##3##s a) { __builtin_ftl_vast3(0x0C004000L | __FTLN_M##s | __FTLN_ST##k | __FTLN_LIST(3), p, &a.val[0], &a.val[1], &a.val[2]); } \
  inline void vst4##w##_##s(__ftl_e##s* p, __ftl_##k##4##s a) { __builtin_ftl_vast4(0x0C000000L | __FTLN_M##s | __FTLN_ST##k | __FTLN_LIST(4), p, &a.val[0], &a.val[1], &a.val[2], &a.val[3]); }
#define __FTLN_STd __FTLN_a(1)
#define __FTLN_STq __FTLN_Q
#define __FTLN_MEMS(s) __FTLN_MEM(s, d, , 8) __FTLN_MEM(s, q, q, 16)
#define __FTLN_MEMNS(s) __FTLN_MEMN(s, d, , 8) __FTLN_MEMN(s, q, q, 16)
// Structures of 64-bit elements: one vector each in the narrow form.
#define __FTLN_MEM64(s)                                                                                        \
  __FTLN_MEM34(s, q, q)                                                                                        \
  inline __ftl_q2##s vld2q_##s(const __ftl_e##s* p) { __ftl_q2##s t = vld1q_##s##_x2(p), r; r.val[0] = vuzp1q_##s(t.val[0], t.val[1]); r.val[1] = vuzp2q_##s(t.val[0], t.val[1]); return r; } \
  inline void vst2q_##s(__ftl_e##s* p, __ftl_q2##s a) { vst1q_##s(p, vzip1q_##s(a.val[0], a.val[1])); vst1q_##s(p + 2, vzip2q_##s(a.val[0], a.val[1])); } \
  inline __ftl_d2##s vld2_##s(const __ftl_e##s* p) { return vld1_##s##_x2(p); }                                \
  inline __ftl_d3##s vld3_##s(const __ftl_e##s* p) { return vld1_##s##_x3(p); }                                \
  inline __ftl_d4##s vld4_##s(const __ftl_e##s* p) { return vld1_##s##_x4(p); }                                \
  inline void vst2_##s(__ftl_e##s* p, __ftl_d2##s a) { vst1_##s##_x2(p, a); }                                  \
  inline void vst3_##s(__ftl_e##s* p, __ftl_d3##s a) { vst1_##s##_x3(p, a); }                                  \
  inline void vst4_##s(__ftl_e##s* p, __ftl_d4##s a) { vst1_##s##_x4(p, a); }
__FTLN_EACH(__FTLN_MEMS)
__FTLN_MEMNS(s8) __FTLN_MEMNS(s16) __FTLN_MEMNS(s32) __FTLN_MEMNS(u8) __FTLN_MEMNS(u16) __FTLN_MEMNS(u32)
__FTLN_MEMNS(p8) __FTLN_MEMNS(p16) __FTLN_MEMNS(f16) __FTLN_MEMNS(f32)
__FTLN_MEM64(s64) __FTLN_MEM64(u64) __FTLN_MEM64(p64) __FTLN_MEM64(f64)
#endif
