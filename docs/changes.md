# Changes

## 0.5.5-donner.1 (2026-12-29)

A release of the fork at https://github.com/jwmcglynn/ftlc, based on 0.5.5. `ftlc upgrade` installs releases of the
original project, which do not have these changes, also when the version is the same. This release has no Windows
binary; `docs/build.md` describes how to build one.

- A C++ toolchain for Bazel, see `bazel/README.md`.
- macOS: programs can link shared libraries and frameworks. The Bazel toolchain declares parts of some frameworks.
- arm64: `arm_neon.h`.
- Objects carry their headers, and `ftlc ar` writes archives.
- C and C++ files of one program can read the same headers with other macros, and declare the same types and functions
  in other ways.
- Linux: a program linked with `-ldl` can load shared libraries. It then needs glibc at run time; `-static` and
  `-fno-dlopen` keep it static.
- macOS: threads run on the stack that `pthread_attr_setstack` gives them.
- `-fdebug-compilation-dir`.
- Faster large links on Linux machines with little free contiguous memory.
- Linux: programs no longer ask for huge pages, which could stop them for seconds on a busy machine.
- Linux and macOS: files with a descriptor from 256 to 1023 can be read with `FILE*` streams.

## 0.5.5 (2026-12-29)

- Many more Linux library names: the `<linux/input.h>`, netlink, capability and `<linux/hidraw.h>` definitions, the extended-attribute calls, `dup3`, `waitid`, `copy_file_range`, `setns`, `unshare`, the `*64` file functions and others. `__has_include` finds the Linux headers the library provides.
- `__builtin_clear_padding`, `__cxa_demangle`.
- `std::print` and `std::println` are declared only with `<print>`.
- A `switch` on a floating-point or pointer value is an error, as in GCC and Clang (it was a warning).
- The release has FTLC itself as a WebAssembly module (experimental): `ftlc-wasm64-wasi.wasm` and `ftlc-wasm32-wasi.wasm`.
- Various bug fixes and performance improvements.

## 0.5.4 (2026-12-29)

- `musttail` (`__attribute__((musttail))`, `[[gnu::musttail]]`, `[[clang::musttail]]`): the call is a jump when all its arguments are passed in registers, at `-O0` too on x86-64 and WebAssembly; any other `musttail` call gets a `-Wmusttail` warning that says why.
- An explicit `-O` on a command that links object files is the level of that link.
- Various bug fixes and performance improvements.

## 0.5.3 (2026-12-28)

- More Linux library names: `close_range`, `mkdirat`, `fchmodat`, `preadv`, `pwritev`, `splice`, `sendfile`, `<linux/openat2.h>` and others.
- Various bug fixes and performance improvements.

## 0.5.2 (2026-12-28)

- Various bug fixes and performance improvements.

## 0.5.1 (2026-12-28)

- Various bug fixes and performance improvements.

## 0.5.0 (2026-12-28)

- Static position-independent executables with `-pie`.
- The C++17 Bessel functions (`std::cyl_bessel_j` and the others).
- `[[likely]]` and `[[unlikely]]` on `case` labels, and `__builtin_expect` on a `switch` value, are honored.
- arm64 Linux: `ftlc` and the programs it builds run on ARMv8.0 CPUs (Raspberry Pi 3 and 4); inline assembly for hints, barriers and system registers.
- Various bug fixes and performance improvements.

## 0.4.28 (2026-12-27)

- Various bug fixes and performance improvements.

## 0.4.27 (2026-12-27)

- An executable for x64-windows.
- Various bug fixes and performance improvements.

## 0.4.26 (2026-12-26)

- Various bug fixes and performance improvements.

## 0.4.25 (2026-12-26)

- Various bug fixes and performance improvements.

## 0.4.24 (2026-12-26)

- Various bug fixes and performance improvements.

## 0.4.23 (2026-12-26)

- Executables for a64-linux and a64-macos.
- Various bug fixes and performance improvements.

## 0.4.22 (2026-12-25)

The first release.

- A C23 and C++23 compiler with its own C and C++ libraries, in one static binary.
- C23 with GNU extensions by default; C99, C11 and C17 with `-std=`. C++23; older `-std=c++` values compile as
  C++23.
- x86-64 Linux; arm64 Linux, macOS, Windows and WebAssembly (WASI) are experimental and built from source.

News and later releases: https://rysana.com/ftlc/news
