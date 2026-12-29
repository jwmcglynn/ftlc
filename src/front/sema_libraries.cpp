// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

// The functions and objects of shared libraries, for a link on macOS: what the program declares with C linkage and does
// not define is bound to the first library that exports it, and libraries can call the program's function pointers.

#include "front/parser_impl.h"

namespace Ftl {

void Parser::open_libraries() {
    library_pointers_.open = true;
    Func* init = rt("__ftl_host_init");
    use(init);
    drain_lazy();
    Override in_init(fn_, init);
    init->body->list().push_back(expr_stmt(call(rt("__ftl_native_init"), {}, {}), {}));
}

// The name that a library has for a declaration, or nothing if it is not one of C
String Parser::library_name(u32 name, SrcLoc loc, bool c_name) const {
    if (auto it = lx_.asm_labels.find(u64{name} << 32 | loc.line); it != lx_.asm_labels.end()) {
        StringView label = interner().name(it->second);
        return String(label.starts_with('_') ? label.substr(1) : label);
    }
    StringView n = interner().name(name);
    if (usize at = n.rfind("::"); at != StringView::npos) {
        if (!c_name) return {};
        n.remove_prefix(at + 2);
    }
    return String(n);
}
String Parser::library_name(const Func* f) const {
    if (f->cls || f->runtime || f->tmpl_inst || (f->attrs & FnAttr::Internal) || prog_.host_names.contains(f)
        || !(f->extern_c || f->c_linkage || (!unit_langs_ && !cxx())))
        return {};
    String n = library_name(f->name, f->loc, true);
    auto own = runtime_.find(n);
    return own != runtime_.end() && own->second->c_runtime ? String() : n;
}

i64 Parser::library_import(const String& name, bool weak, SrcLoc loc) {
    if (name.empty()) return -1;
    auto [it, fresh] = library_imports_.try_emplace(name, -1);
    if (!fresh) {
        if (it->second >= 0) prog_.imports[usize(it->second)].weak &= weak;
        return it->second;
    }
    LinkLibraries::Symbol s{};
    if constexpr (target_os_macos) s = parse_setup.libraries->find(name);
    if (!s.library) return -1;
    if (s.per_thread)
        fatal(loc, "'{}' is a thread-local variable of a shared library, which FTLC does not support", name);
    prog_.imports.push_back({name, s.library, weak});
    return it->second = i64(prog_.imports.size()) - 1;
}

Var* Parser::library_slot(u32 import) {
    Var*& g = library_slots_[import];
    if (!g) g = new_global("__ftl_library." + prog_.imports[import].name, long_type), g->rare.own().import = import + 1;
    return g;
}

// What the address of a function that has no body yet names, if a library has it. bind_libraries decides what it is.
Var* Parser::library_object(Func* f) {
    if (auto it = library_objects_.find(f); it != library_objects_.end()) return it->second;
    bool weak = (f->attrs & FnAttr::Weak) != 0;
    if (library_import(library_name(f), weak, f->loc) < 0) return nullptr;
    Var* v = new_global(String(interner().name(f->name)), char_type);
    v->loc = f->loc;
    (weak ? v->weak_undef : v->undefined) = true;
    return library_objects_[f] = v;
}

// Whether FTLC's own calls pass everything as Apple's arm64 does: words and doubles, all in registers
static bool plain_call(const Type* t) {
    int ints = 0, floats = 0;
    auto word = [](const Type* p) {
        return p->kind == TypeKind::Ref ? !p->copy_in : p->is_scalar() && !p->mem_of && (p->size == 8 || (p->size == 4 && !p->is_float()));
    };
    for (const Type* p : t->params) {
        if (!word(p)) return false;
        ++(p->kind != TypeKind::Ref && p->is_float() ? floats : ints);
    }
    return !t->variadic && !t->noproto && ints <= 8 && floats <= 8 && (t->base->kind == TypeKind::Void || word(t->base));
}

bool Parser::bind_libraries() {
    bool changed = false;
    for (usize k = 0; k < prog_.funcs.size(); ++k) {
        Func* f = prog_.funcs[k];
        if (f->body || f->link || f->runtime || f->lazy || f->queued || !f->referenced || library_bound_.contains(f)) continue;
        bool weak = (f->attrs & FnAttr::Weak) != 0;
        i64 import = library_import(library_name(f), weak, f->loc);
        if (import < 0) continue;
        changed = true;
        library_bound_.insert(f);
        library_types(f->ty);
        if (!weak && plain_call(f->ty)) {
            prog_.library_calls[f] = u32(import);
            continue;
        }
        if (auto it = class_varargs_.find(f); it != class_varargs_.end())
            fatal(it->second, "'{}' is in a shared library: FTLC passes only numbers and pointers as its variadic arguments",
                  String(interner().name(f->name)));
        Func* w = internal_func(interner().intern("__ftl_library_call." + String(interner().name(f->name))), f->ty->base, f->ty->params);
        w->hidden = f->hidden, w->ty->variadic = f->ty->variadic;
        Var* va = nullptr;
        if (f->ty->variadic) w->params.push_back(w->va = va = new_var(0, ptr(char_type))), w->locals.push_back(va);
        Override in_w(fn_, w);
        Stmt* body = raw_block_call(w, f->ty, f->hidden, f->ty->params.size(), var_ref(library_slot(u32(import)), f->loc), va, f->loc);
        if (!body)
            fatal(f->loc, "'{}' is in a shared library, and FTLC cannot pass or return a type of its signature to other code: '{}'",
                  String(interner().name(f->name)), Types::display(f->ty));
        w->body = body;
        f->link = w;
    }
    for (auto [f, v] : library_objects_) {
        if (v->slot() || v->fixed_address()) continue;
        changed = true;
        Func* t = f;
        while (t->link && !library_bound_.contains(t)) t = t->link;
        if (t->body) v->rare.own().fixed_address = true, v->const_value = func_id(t, visible_func_type(t)), use(t);
        else v->rare.own().slot = library_slot(u32(library_import(library_name(f), (f->attrs & FnAttr::Weak) != 0, f->loc)));
        library_types(f->ty);
    }
    for (usize k = 0; k < prog_.globals.size(); ++k) {
        Var* g = prog_.globals[k];
        if (!g || !(g->undefined || g->weak_undef) || g->slot() || g->fixed_address() || !g->referenced) continue;
        StringView n = interner().name(g->name);
        usize at = n.rfind("::");
        bool c_name = at != StringView::npos && extern_c_vars_.contains(interner().intern(n.substr(at + 2)));
        i64 import = library_import(library_name(g->name, g->loc, c_name), g->weak_undef, g->loc);
        if (import < 0) continue;
        changed = true;
        g->rare.own().slot = library_slot(u32(import));
        library_types(g->ty);
    }
    return changed;
}

// What a type passes, for telling apart the functions that a library may call
static String raw_shape(const Type* fty) {
    String s;
    auto add = [&](const Type* t) {
        if (t->kind == TypeKind::Void) return s += 'v', true;
        RawPass r = raw_pass(t);
        if (t->kind == TypeKind::Ref) t = t->copy_in ? t->base : nullptr;
        if (r.kind == RawPass::None) return false;
        s += "nwfa"[r.kind];
        s += std::to_string(!t ? 8 : r.kind == RawPass::Floats ? r.part * 8 + r.at.size() : r.kind == RawPass::Words ? t->size : 0);
        return true;
    };
    if (fty->variadic || !add(fty->base) || !std::ranges::all_of(fty->params, add)) return {};
    return s;
}
// Finds the types of the functions that a library can get from an object of this type.
void Parser::library_types(const Type* t) {
    Vec<const Type*> work{t};
    while (!work.empty()) {
        t = take_back(work);
        if (!t || t->mem_of) continue;
        if (t->is_struct()) {
            if (!t->sd || !t->sd->complete || !library_pointers_.walked.insert(t->sd).second) continue;
            for (const Field& f : t->sd->fields) work.push_back(f.ty);
            for (const BaseSpec& b : t->sd->bases) work.push_back(b.ty);
        } else if (t->kind == TypeKind::Ptr || t->kind == TypeKind::Ref || t->kind == TypeKind::Array) {
            work.push_back(t->base);
        } else if (t->kind == TypeKind::Func && library_pointers_.walked.insert(t).second) {
            if (String s = raw_shape(t); !s.empty()) library_pointers_.shapes.insert(std::move(s));
            work.push_back(t->base);
            work.insert(work.end(), t->params.begin(), t->params.end());
        }
    }
}

// void entry(long* regs, char* stack): calls f with the arguments that other code passed, and leaves the result in regs
Func* Parser::native_entry(Func* f) {
    constexpr i64 x8 = 8 * 8, floats_at = 9 * 8;
    SrcLoc loc{};
    Type* bytes = ptr(char_type);
    Func* d = internal_func(interner().intern("__ftl_entry." + String(interner().name(f->name)) + "." + std::to_string(library_pointers_.entries.size())),
                            void_type, {ptr(long_type), bytes});
    d->is_noexcept = d->strict_noexcept = true;
    Override in_d(fn_, d);
    Override keep_ret(ret_slot_, ret_slot_);
    usize mark = temps_.size();
    auto at = [&](Var* from, i64 off, Type* t) {
        return pun(un(ExprKind::Deref, t, cast(bin(ExprKind::Add, bytes, cast(var_ref(from, loc), bytes), int_lit(off, long_type, loc)), ptr(t))));
    };
    auto inside = [&](Var* v, i64 off, Type* t) {
        return pun(un(ExprKind::Deref, t, cast(bin(ExprKind::Add, bytes, cast(addr_of(var_ref(v, loc)), bytes), int_lit(off, long_type, loc)), ptr(t))));
    };
    Var *regs = d->params[0], *stack = d->params[1];
    i64 ints = 0, floats = 0, used = 0;
    auto on_stack = [&](i64 size, i64 align, Type* t) {
        used = (used + align - 1) & -align;
        Expr* e = at(stack, used, t);
        used += size;
        return e;
    };
    Stmt* body = mk_stmt(StmtKind::Block, loc);
    auto run = [&](Expr* e) { body->list().push_back(expr_stmt(cast(e, void_type), loc)); };
    Vec<Expr*> args;
    for (usize i = f->hidden; i < f->ty->params.size(); ++i) {
        Type* t = f->ty->params[i];
        RawPass h = raw_pass(t);
        bool pointer = h.kind == RawPass::Address || (t->kind == TypeKind::Ref && !t->copy_in);
        bool moved = h.kind == RawPass::Address || (t->kind == TypeKind::Ref && t->rref);
        if (t->kind == TypeKind::Ref) t = t->base;
        t = Types::unqual(t);
        Expr* a;
        if (pointer) {
            a = ints < 8 ? at(regs, 8 * ints++, ptr(t)) : on_stack(8, 8, ptr(t));
            a = un(ExprKind::Deref, t, a);
        } else if (h.kind == RawPass::Floats) {
            i64 n = i64(h.at.size());
            Type* part = h.part == 4 ? float_type : double_type;
            if (floats + n > 8) floats = 8, a = on_stack(t->size, h.part, t);
            else if (t->is_scalar()) a = at(regs, floats_at + 8 * floats++, t);
            else {
                Var* v = new_temp(t, loc);
                for (i64 k = 0; k < n; ++k) run(assign(inside(v, h.at[usize(k)], part), at(regs, floats_at + 8 * (floats + k), part)));
                floats += n;
                a = var_ref(v, loc);
            }
        } else if (t->is_scalar()) {
            a = ints < 8 ? at(regs, 8 * ints++, t) : on_stack(t->size, t->size, t);
        } else {
            i64 words = (t->size + 7) / 8;
            a = ints + words <= 8 ? at(regs, 8 * ints, t) : on_stack(8 * words, 8, t);
            ints = ints + words <= 8 ? ints + words : 8;
        }
        args.push_back(moved || (!pointer && t->is_class()) ? as_xvalue(a) : a);
    }
    Type* rt = f->ty->base;
    Expr* c = call_func(f, std::move(args), loc);
    if (rt->kind == TypeKind::Void) run(c);
    else if (rt->kind == TypeKind::Ref) run(assign(at(regs, 0, long_type), cast(addr_of(c), long_type)));
    else if (RawPass h = raw_pass(rt); h.kind == RawPass::Address) {
        Expr* to = un(ExprKind::Deref, rt, at(regs, x8, ptr(rt)));
        run(rt->is_class() && cxx() ? copy_into(to, c, loc, true) : assign(to, c));
    } else if (rt->is_scalar()) {
        run(h.kind == RawPass::Floats ? assign(at(regs, floats_at, rt), c) : assign(at(regs, 0, long_type), cast(c, long_type)));
    } else {
        Var* v = new_temp(Types::unqual(rt), loc);
        run(rt->is_class() && cxx() ? copy_into(var_ref(v, loc), c, loc, true) : assign(var_ref(v, loc), c));
        if (h.kind == RawPass::Floats) {
            Type* t = h.part == 4 ? float_type : double_type;
            for (usize k = 0; k < h.at.size(); ++k) run(assign(at(regs, floats_at + 8 * i64(k), t), inside(v, h.at[k], t)));
        } else {
            for (i64 k = 0; k < i64(rt->size);) {
                i64 left = rt->size - k;
                Type* t = left >= 8 ? ulong_type : left >= 4 ? uint_type : left >= 2 ? ushort_type : uchar_type;
                run(assign(at(regs, k, t), inside(v, k, t)));
                k += t->size;
            }
        }
    }
    if (temps_.size() > mark) {
        if (Expr* t = flush_temps(mark)) run(t);
        temps_.resize(mark);
    }
    d->body = body;
    return d;
}

bool Parser::build_native_entries() {
    LibraryPointers& p = library_pointers_;
    for (auto& [key, info] : fp_dispatchers_)
        if (!info.wrapper && info.user_call && (fp_raw_.contains(info.sk) || fp_open_.contains(info.sk))) library_types(info.fty);
    bool changed = false;
    for (usize k = 0; k < func_by_id_.size(); ++k) {
        Func* f = func_by_id_[k];
        if (p.entries.contains(f) || (f->cls && !f->is_static) || ((f->attrs & FnAttr::Weak) && !f->body && !f->link)) continue;
        String shape = raw_shape(f->ty);
        if (shape.empty() || !(p.shapes.contains(shape) || fp_cast_fns_.contains(f) || fp_cast_from_.contains(sig_key(visible_func_type(f)))))
            continue;
        p.entries[f] = nullptr;
        p.cases.push_back({id_case(func_ids_[f]), p.entries[f] = native_entry(f)});
        prog_.entry_address[p.entries[f]] = func_ids_[f];
        changed = true;
    }
    Func* called = rt("__ftl_native_called");
    if (called->link && !changed) return false;
    SrcLoc loc{};
    if (!called->link) {
        Func* d = internal_func(called->name, void_type, {ptr(long_type), ptr(char_type), long_type});
        d->attrs |= FnAttr::NoInline;
        called->link = d;
    }
    Func* d = called->link;
    Override in_d(fn_, d);
    Stmt *sw = mk_stmt(StmtKind::Switch, loc), *body = mk_stmt(StmtKind::Block, loc);
    sw->expr = id_key(var_node(d->params[2], long_type, loc));
    for (auto [k, f] : p.cases) {
        Stmt* cs = mk_stmt(StmtKind::Case, loc);
        cs->case_value = k;
        sw->list().push_back(cs);
        body->list().push_back(cs);
        body->list().push_back(expr_stmt(call(f, {var_ref(d->params[0], loc), var_ref(d->params[1], loc)}, loc), loc));
        body->list().push_back(mk_stmt(StmtKind::Return, loc));
    }
    sw->body = body;
    d->body = block_of({sw, expr_stmt(cast(call(rt("__ftl_native_bad_call"), {}, loc), void_type), loc)}, loc);
    return true;
}

}
