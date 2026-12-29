// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

// Op::Neon, and Op::VMem on arm64: the immediate holds the instruction word with its registers left zero in the low
// half, and how to fill them in above it. The builtins __builtin_ftl_va* in rt/prelude/neon.hpp make them.
#pragma once
#include "ir/ir.h"

namespace Ftl::IR {

// What a register holds: a whole vector, the low 64 or 32 bits of one, or a general register.
enum class NeonArg : u8 { Q, D, S, W, X };
constexpr i64 neon_result_shift = 32, neon_arg_shift = 35;  // three bits each: the result, then the operands
constexpr i64 neon_tied = 1LL << 44;    // the first operand is in Rd; the others are in Rn and Rm
constexpr i64 neon_pair = 1LL << 45;    // the first two operands are a table in registers that follow each other (Rn)
constexpr i64 neon_low = 1LL << 46;     // the low part of the operand: nothing to do if the register is the same
constexpr i64 neon_list = 1LL << 47;    // VMem: the results or operands are registers that follow each other (Rt),
                                        // all of the first operand's type
constexpr i64 neon_count_shift = 48;    // neon_list: how many less one, two bits
constexpr i64 neon_index_shift = 52;    // neon_list, loads: which of the registers is the result, two bits
constexpr i64 neon_wide_high = 1LL << 50;  // with the Q bit the D operands are the upper halves of Q operands
constexpr i64 neon_narrow = 1LL << 51;     // with the Q bit and the low half as a tied first operand it makes a whole vector
constexpr i64 neon_q = 1LL << 30;

[[nodiscard]] constexpr NeonArg neon_result(i64 enc) { return NeonArg(enc >> neon_result_shift & 7); }
[[nodiscard]] constexpr NeonArg neon_arg(i64 enc, usize k) { return NeonArg(enc >> (neon_arg_shift + 3 * k) & 7); }
[[nodiscard]] constexpr u32 neon_count(i64 enc) { return u32(enc >> neon_count_shift & 3) + 1; }
[[nodiscard]] constexpr Ty neon_ty(NeonArg a) {
    constexpr Ty ty[] = {Ty::V128, Ty::F64, Ty::F32, Ty::I32, Ty::I64, Ty::None, Ty::None, Ty::None};
    return ty[u8(a)];
}
// Loads and stores that the vectorizer makes of elements with fields: the immediate is not an instruction word.
[[nodiscard]] inline bool is_vector_fields(const Inst* i) {
    return i->op == Op::VMem && !is_prefetch(i) && u64(i->imm) < 4096;
}
constexpr i64 neon_high_half =
    0x5E180400 | i64(NeonArg::D) << neon_result_shift | i64(NeonArg::Q) << neon_arg_shift;
constexpr i64 neon_low_half = neon_low | i64(NeonArg::D) << neon_result_shift | i64(NeonArg::Q) << neon_arg_shift;
constexpr i64 neon_combine = 0x6E180400 | neon_tied | i64(NeonArg::Q) << neon_result_shift
    | i64(NeonArg::D) << neon_arg_shift | i64(NeonArg::D) << (neon_arg_shift + 3);

bool simplify_neon(const Module& m, Function& f);

}
