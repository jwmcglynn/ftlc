# macOS (Apple silicon)

Experimental: macOS 11 or later on Apple silicon (no Intel Macs, no iOS).

- Output: a signed Mach-O executable.
- Programs see FTLC's own C library; Linux-only calls (`epoll`, `inotify`, ...) are compile errors.
- Apple's SDK headers (AppKit, Foundation, `<dispatch/dispatch.h>`) do not compile.
- `int64_t` is `long` (Apple: `long long`); `long double` is 8 bytes.
- No `-S`, no dylibs, no other compilers' objects.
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
