// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

#pragma once
#include "front/ast.h"
#include "front/lexer.h"
#include "ir/passes.h"
#include "support/libraries.h"

namespace Ftl {

Program parse(LexResult& lx, usize user_start, bool cxx);
// The name of a C++ function of the program parsed last, for the link to match uses in one file with members of an archive
String link_key(const Func* f);

struct ParseSetup {
    const Vec<u8>* main_lines = nullptr;
    const Vec<u8>* foreign_lines = nullptr;
    const Vec<Pair<u32, u32>>* line_reads = nullptr;
    const Vec<Pair<u32, u32>>* foreign_reads = nullptr;
    const Vec<Vec<u32>>* unit_reads = nullptr;
    const Vec<Vec<u32>>* exact_reads = nullptr;
#if !FTLC_CUDA
    const Vec<Vec<u32>>* read_after = nullptr;
#endif
#if FTLC_CUDA
    const Vec<Vec<u32>>* read_after = nullptr;
    const Vec<Vec<String>>* unit_includes = nullptr;
#endif
    const Vec<u8>* unit_langs = nullptr;
#if FTLC_CUDA
    const Vec<u8>* unit_cuda = nullptr;
#endif
    usize c_lib_begin = 0, c_lib_end = 0;
    bool object = false;  // one file, for a link that takes it for what it defines
    bool main_optional = false;
    LinkLibraries* libraries = nullptr;  // of a link for macOS
};
extern ParseSetup parse_setup;

void report_unused_functions(const Program& prog, const UnorderedSet<const Func*>& reached);
void report_inline_notes(const Program& prog, Vec<IR::InlineNote> notes);

void set_target_vector_bytes(int bytes);
extern int target_vector_bytes;
extern u64 target_isa_bits;
inline constexpr u64 isa_lowered = u64{1} << 63;
extern u64 (*target_attr_isa)(StringView spec);

}
