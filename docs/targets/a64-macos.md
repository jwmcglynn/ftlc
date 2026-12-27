# macOS (Apple silicon)

Experimental: macOS 11 or later on Apple silicon (no Intel Macs, no iOS).

- Output: a signed Mach-O executable.
- Programs see FTLC's own C library; Linux-only calls (`epoll`, `inotify`, ...) are compile errors.
- Apple's framework headers (AppKit, Foundation, `<dispatch/dispatch.h>`) do not compile.
- `int64_t` is `long` (Apple: `long long`); `long double` is 8 bytes.
- No `-S`, no dylibs, no other compilers' objects.
- Install: `curl -fsSL https://ftlc.sh | bash`; `ftlc upgrade` works too. `ftlc` is not notarized: if you downloaded
  it with a browser, `xattr -d com.apple.quarantine ftlc` (curl sets no quarantine attribute).
- `-g` writes the symbol table and the types, but no function or line information yet.
- A call through the address of a system function (from `dlsym`, or `objc_msgSend` cast to a function type) can pass up
  to 15 integer or pointer arguments and 8 floating-point ones. One that needs more, takes `...`, or takes or returns a
  class by value ends the program with a message.
