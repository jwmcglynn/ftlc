# macOS (Apple silicon)

Experimental: macOS 11 or later on Apple silicon (no Intel Macs, no iOS).

- Output: a signed Mach-O executable.
- Programs see FTLC's own C library; Linux-only calls (`epoll`, `inotify`, ...) are compile errors.
- Apple's SDK headers (AppKit, Foundation, `<dispatch/dispatch.h>`) do not compile.
- `int64_t` is `long` (Apple: `long long`); `long double` is 8 bytes.
- No `-S`, no `-shared`, no other compilers' objects. Programs can link
  [shared libraries](#shared-libraries-and-frameworks).
- Install: `curl -fsSL https://ftlc.sh | bash`; `ftlc upgrade` works too. `ftlc` is not notarized: if you downloaded
  it with a browser, `xattr -d com.apple.quarantine ftlc` (curl sets no quarantine attribute).
- `-g` writes the symbol table and the types, but no function or line information yet.
- `__attribute__((import_module("<path of a dylib or framework>"), import_name("<symbol>")))` on a declaration binds a
  function of any system library. `dlopen`, `dlsym`, `dlclose`, `dlerror` and `dladdr` are the system's: `dlsym` also
  finds variables and `objc_msgSend`, but not the functions of the program itself.
- A call through the address of a system function (from `dlsym`, or `objc_msgSend` cast to a function type) passes
  classes by value as Apple's arm64 does. With a type that it cannot pass that way, it ends the program with a message:
  one that takes `...`, a class with an alignment over 8, without members or with a union that holds a floating-point
  member, `_Float16`, `__int128`, `_Complex`, vectors, and classes where only one of copy and move is trivial.
- A system library may call a function with `__attribute__((export_name("<symbol>")))` on a thread of its own. The
  thread gets the program's thread-local storage, whose destructors run when it ends.
- Blocks work in C++ as arguments of a call (`f(^(int n) { ... })`), with up to seven integer or pointer parameters in
  registers and the rest on the stack. Parameters and results are numbers or pointers. A block lives until the end of
  its statement, so what keeps it must copy it, as the system's functions do. It captures copies, and what references
  refer to; a `__block` variable is `const`. A block that directly initializes a variable or is returned directly is a
  compile error, and so is one in a call that `*`, `&` or `&&` precedes. The program cannot call a block that it was
  given. No Objective-C: Apple's C++ headers for Metal compile with declarations for the few functions they use.

## Shared libraries and frameworks

```sh
clang -dynamiclib -fobjc-arc window.m -framework AppKit -install_name @rpath/libwindow.dylib -o lib/libwindow.dylib
ftlc main.cpp -Llib -lwindow -Wl,-rpath,@executable_path/lib -framework Metal -lobjc -o app
```

A program can link shared libraries that another compiler built, such as one for its Objective-C sources, and the
system's.

- `lib<name>.dylib` or `.tbd` by path, `-L<dir> -l<name>`, `-weak-l<name>`, `-weak_library <path>`, `-framework <name>`,
  `-weak_framework <name>`, `-F<dir>` and `-rpath <dir>` work, alone, in `-Wl,` and with `-Xlinker`. The files are thin
  or universal and need an arm64 part. The system's libraries exist only in memory, so the link loads them to look.
- A function or variable binds by its C name: one that the program declares with C linkage, uses and does not define.
  The first library on the command line that exports it has it. What the program or an archive defines wins, and so do
  the functions of FTLC's own C library. A C++ function has no such name: give the library an `extern "C"` interface.
- A name that is nowhere is an error at the link; `weak` and `weak_import` declarations are null instead.
- The system's own C library is not searched, because FTLC's takes its place: for a function that only the system's has,
  add `-lSystem`.
- Calls follow Apple's arm64 ABI, with any number of arguments and classes by value. Variadic arguments are numbers and
  pointers, up to 120 words. A type that cannot be passed is an error at the link: a class with an alignment over 8,
  without members or with a union that holds a floating-point member, `_Float16`, `__int128`, `_Complex`, vectors, and
  classes where only one of copy and move is trivial.
- The library can call the program's function pointers, on any thread, wherever it gets them from: arguments, members of
  structs, tables, `void*`. They take and return what calls can, but no `...`. If the library gets a function in a way
  that no declaration shows, calling it ends the program with a message.
- Memory goes back to the side that allocated it: `free` and `delete` of one side do not know the other's heap. The
  same is true of `FILE*`, `errno` and `thread_local` variables. A `thread_local` variable of a library cannot be used.
- No exceptions cross: one that leaves a function that a library called ends the program, and the program must not call
  a library function that throws. A class with virtual functions, or of the standard library, means nothing to the
  other side.
- In such a program, function pointers are addresses in a table that the start of the program maps at a fixed place
  (`0x5f0000000000`). If something else has that place, the program ends with a message. `dlsym` still does not find the
  program's own functions.

## `<arm_neon.h>`

`<arm_neon.h>` works in C and C++ on macOS and Linux, and `__ARM_NEON` is defined. It has the integer, polynomial,
`float` and `double` intrinsics of ARMv8.0, including those with `_lane`, `_laneq`, `_n` and `_high`, the table lookups,
and loads and stores of up to four vectors. Most of them are one instruction.

- Not there: `poly128_t`, `bfloat16`, arithmetic on `float16x4_t` and `float16x8_t` (only loads, stores, moves and
  conversions), a few scalar forms (`vqdmullh_s16`, `vqdmlalh_s16`, `vrecpxs_f32`, `vpmaxs_f32`, `vcvtxd_f32_f64`,
  `vcvts_n_f32_s32` and their relatives), and the intrinsics of optional extensions: AES (with `vmull_p64`), SHA, dot
  product, matrix multiplication, `vcmla`, `vqrdmlah`, `vrnd32x`. Their `__ARM_FEATURE_` macros are not defined.
- Vectors of the same size convert to each other without a cast, as with Clang.
- `poly8x8_t` is the same type as `uint8x8_t`, and so on, so functions cannot be overloaded on the two.
- `float16x4_t` and `float16x8_t` have no operators and no subscripts.
- `vfmaq_f32(a, b, c)` is fused. `a + b * c` is not: GCC and Clang may fuse it.
- When more than one operand of `vfma`, `vfms`, `vmla` or `vmls` is a NaN, the NaN of the result can be another one
  than with Clang.
- An assembly file (`.S`) is accepted only if nothing is left of it after preprocessing.
