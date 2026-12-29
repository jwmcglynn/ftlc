// MIT License, see LICENSE
// Copyright (c) 2026 Rysana, Inc.

//@section *
// What the parser makes of Apple's blocks. The system calls the three addresses of __ftl_block_entry, which lead to
// run, copy and drop below; regs has x0-x7, x8 and d0-d7, and takes the result.
#if defined(__APPLE__)
struct __ftl_block_tag;
extern "C" long __ftl_block_entry(long which);
extern "C" void* __darwin_dlsym(void*, const char*);
struct __ftl_block_about { unsigned long reserved, size; long copy, dispose; };
struct __ftl_block_head {
  void* isa;
  int flags, reserved;
  long invoke;
  const __ftl_block_about* about;
  void (*run)(long* regs, char* stack);
  void (*copy)(void* to, const void* from);
  void (*drop)(void* block);
};
struct __ftl_block_args {
  long* regs;
  char* stack;
  int ints, floats;
  unsigned long used;
  template <class T> T take() {
    static_assert(__is_scalar(T) && sizeof(T) <= 8, "a block with a parameter that is no number or pointer is not supported by FTLC yet");
    char* p;
    if (__is_floating_point(T) && floats < 8) p = (char*)(regs + 9 + floats++);
    else if (!__is_floating_point(T) && ints < 8) p = (char*)(regs + ints++);
    else {
      used = (used + sizeof(T) - 1) & -sizeof(T);
      p = stack + used;
      used += sizeof(T);
    }
    T v;
    __builtin_memcpy(&v, p, sizeof v);
    return v;
  }
};
template <class F, class R, class... A> struct __ftl_block : __ftl_block_head {
  F f;
  using pointer = R (*)(__ftl_block_tag, A...);
  template <class... B> static void call(F& f, long* regs, B... b) {
    if constexpr (__is_void(R)) f(b...);
    else {
      static_assert(__is_scalar(R) && sizeof(R) <= 8, "a block with a result that is no number or pointer is not supported by FTLC yet");
      R r = f(b...);
      if constexpr (__is_integral(R) || __is_enum(R)) regs[0] = (long)r;
      else __builtin_memcpy(regs + (__is_floating_point(R) ? 9 : 0), &r, sizeof r);
    }
  }
  struct caller {
    caller(F& f, long* regs, A... a) { call<A...>(f, regs, a...); }
  };
  static void run_it(long* regs, char* stack) {
    __ftl_block_args in{regs, stack, 1, 0, 0};
    caller{((__ftl_block*)regs[0])->f, regs, in.template take<A>()...};
  }
  static void copy_it(void* to, const void* from) { ::new ((void*)&((__ftl_block*)to)->f) F(((const __ftl_block*)from)->f); }
  static void drop_it(void* block) { ((__ftl_block*)block)->f.~F(); }
  explicit __ftl_block(F& g) : f(static_cast<F&&>(g)) {
    static const __ftl_block_about of{0, sizeof(__ftl_block), __ftl_block_entry(1), __ftl_block_entry(2)};
    isa = __darwin_dlsym((void*)-2, "_NSConcreteStackBlock");
    flags = 1 << 25, reserved = 0;  // it has copy and dispose
    invoke = __ftl_block_entry(0), about = &of;
    run = run_it, copy = copy_it, drop = drop_it;
  }
  __ftl_block(const __ftl_block&) = delete;
  operator pointer() const { return reinterpret_cast<pointer>(reinterpret_cast<long>(this)); }
};
template <class M> struct __ftl_block_of;
template <class C, class R, class... A> struct __ftl_block_of<R (C::*)(A...) const> { using type = __ftl_block<C, R, A...>; };
struct __ftl_block_maker {
  template <class F> typename __ftl_block_of<decltype(&F::operator())>::type operator=(F f) {
    return typename __ftl_block_of<decltype(&F::operator())>::type(f);
  }
};
#endif
