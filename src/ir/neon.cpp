// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

// Combines the vector operations that arm_neon.h makes: halves of vectors that need no instruction of their own,
// operations on upper halves, and constants.
#include "ir/a64_vops.h"
#include "ir/builder.h"
#include "ir/passes.h"
#include "ir/util.h"

namespace Ftl::IR {

namespace {

bool is_low_part(const Inst* i) { return i->op == Op::Neon && (i->imm & neon_low); }
bool is_high_half(const Inst* i) { return i->op == Op::Neon && i->imm == neon_high_half; }

// DUP of a general register, and of the first element of a vector register.
bool is_dup_general(i64 enc) { return (enc & 0xBFE0FC00) == 0x0E000C00; }
bool is_dup_first(i64 enc) {
    i64 size = enc >> 16 & 31;
    return (enc & 0xBFE0FC00) == 0x0E000400 && (size & (size - 1)) == 0;
}
bool is_dup(const Inst* i) { return i->op == Op::Neon && (is_dup_general(i->imm) || (i->imm & 0xBFE0FC00) == 0x0E000400); }
bool is_dup_load(const Inst* i) { return i->op == Op::VMem && (i->imm & 0xBFFFF000) == 0x0D40C000 && !(i->imm & neon_list); }

bool equal_halves(const Module& m, const Function& f, const Inst* i) {
    if (i->ty != Ty::V128) return false;
    if (i->op == Op::VConst) {
        const u8* v = vconst_bytes(m, f, i);
        return !std::memcmp(v, v + 8, 8);
    }
    return is_dup(i) || is_dup_load(i);
}

// The bytes of a DUP whose operand is a constant.
bool dup_constant(const Inst* i, u8* out) {
    if (i->op != Op::Neon || i->ty != Ty::V128) return false;
    const Inst* x = i->ops[0];
    u32 size = u32(i->imm >> 16 & 31), w = size & -size;
    u64 v;
    if (is_dup_general(i->imm) && x->is_const()) v = u64(x->imm);
    else if (is_dup_first(i->imm) && x->op == Op::FConst && (x->ty == Ty::F32 ? w <= 4 : x->ty == Ty::F64))
        v = x->ty == Ty::F64 ? std::bit_cast<u64>(x->fimm) : std::bit_cast<u32>(f32_value(x->fimm));
    else return false;
    for (u32 k = 0; k < 16; ++k) out[k] = u8(v >> 8 * (k % w));
    return true;
}

}

bool simplify_neon(const Module& m, Function& f) {
    Vec<u32> uses(usize(f.next_id), 0);
    for (const Inst* i : insts_of(f))
        for (const Inst* o : i->ops) ++uses[o->id];
    Replacer rep(f);
    bool changed = false, replaced = false;
    for (Block* b : f.blocks)
        for (usize k = 0; k < b->insts.size(); ++k) {
            Inst* i = b->insts[k];
            if (i->op != Op::Neon && (i->op != Op::VMem || is_prefetch(i) || is_vector_fields(i))) continue;
            // A copy to all elements of a short vector is the low half of one to a whole vector.
            if (i->ty == Ty::F64 && (is_dup(i) || is_dup_load(i))) {
                Inst* whole = f.new_inst(i->op, Ty::V128);
                set_operands(whole, i->ops);
                whole->imm = (i->imm | neon_q) & ~(i64{7} << neon_result_shift);
                b->insert_at(k++, whole);
                i->op = Op::Neon;
                i->imm = neon_low_half;
                set_operands(i, {whole});
                changed = true;
                u8 bytes[16];
                if (dup_constant(whole, bytes)) {
                    whole->op = Op::VConst;
                    whole->imm = pool_constant(m, f, bytes, 16);
                    truncate_operands(whole, 0);
                }
                continue;
            }
            if (u8 bytes[16]; dup_constant(i, bytes)) {
                i->op = Op::VConst;
                i->imm = pool_constant(m, f, bytes, 16);
                truncate_operands(i, 0);
                changed = true;
                continue;
            }
            // An instruction reads only the part of a register that it needs.
            for (usize j = i->op == Op::VMem ? 1 : 0; j < i->ops.size(); ++j)
                while (is_low_part(i->ops[j])) {
                    Inst* from = i->ops[j]->ops[0];
                    set_operand(i, j, from);
                    if (usize(from->id) < uses.size()) ++uses[from->id];
                    changed = true;
                }
            if (i->op != Op::Neon) continue;
            if (i->imm & neon_wide_high) {
                bool high = false, all = true;
                for (usize j = 0; j < i->ops.size() && all; ++j) {
                    if (neon_arg(i->imm, j) != NeonArg::D) continue;
                    if (is_high_half(i->ops[j])) high = true;
                    else all = equal_halves(m, f, i->ops[j]);
                }
                if (high && all) {
                    for (usize j = 0; j < i->ops.size(); ++j) {
                        if (neon_arg(i->imm, j) != NeonArg::D) continue;
                        i->imm &= ~(i64{7} << (neon_arg_shift + 3 * i64(j)));
                        if (is_high_half(i->ops[j])) set_operand(i, j, i->ops[j]->ops[0]);
                    }
                    i->imm = (i->imm | neon_q) & ~neon_wide_high;
                    changed = true;
                }
            }
            if (i->imm != neon_combine) continue;
            Inst* lo = i->ops[0];
            Inst* hi = i->ops[1];
            if (is_high_half(hi) && hi->ops[0] == lo) {
                rep.set(i, lo);
                i->dead = true;
                replaced = true;
            } else if (hi->op == Op::Neon && (hi->imm & neon_narrow) && usize(hi->id) < uses.size() && uses[hi->id] == 1) {
                i64 args = hi->imm >> neon_arg_shift & 077;
                i->imm = i64(u32(hi->imm)) | neon_q | neon_tied | i64(NeonArg::D) << neon_arg_shift
                    | args << (neon_arg_shift + 3);
                OpList ops;
                ops.push_back(lo);
                for (Inst* o : hi->ops) ops.push_back(o);
                set_operands(i, ops);
                changed = true;
            }
        }
    if (replaced) rep.apply(f, true);
    return changed || replaced;
}

}
