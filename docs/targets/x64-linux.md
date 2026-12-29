# x86-64 Linux

Stable: the main target, the most optimized and the most tested.

- Output: a static ELF executable; with `-pie` a static PIE, which the kernel loads at a random address.
- The default CPU is Haswell (AVX2). `-march=x86-64` targets any x86-64 CPU, `-march=native` this one; AVX-512
  intrinsics compile under every `-march`, so code that uses them runs only on AVX-512 CPUs.
- A program checks at start that the CPU has the instruction sets its `-march` enables, up to the default's (AVX2);
  on a CPU without, it says so and exits 1, not SIGILL. Newer sets (`-mavx512f`, `-march=znver4` ...) are not
  checked: code that uses them often asks the CPU itself. `-march=x86-64` programs have no check.
- Inline asm (AT&T syntax) and the `<immintrin.h>` intrinsics up to AVX-512 work. Inline asm takes no x87
  constraints (`t`, `u`).
- `-S`, `-g`, `ftlc run` and `--diff-opt` work. With `-g -O0`, gdb breaks at functions and at `file:line`, `bt`
  shows names and lines, and locals, arguments and class members print; library types such as `std::vector` show
  their raw fields.

## Shared libraries (`-fdlopen`, experimental)

With `-fdlopen` the executable starts through glibc's loader, so `dlopen`, `dlsym`, `dlclose`, `dlerror` and `dladdr`
work. `-ldl` at the link does the same, unless `-static`, `-static-pie` or `-fno-dlopen` is given. A program can
then use libraries that exist only as binaries, such as a Vulkan driver. FTLC's own C and C++ libraries are still
built in; glibc is there for the loaded libraries.

- The program needs glibc at run time (not musl).
- A loaded function can take up to 15 integer or pointer arguments and 8 floating-point ones. A call through a
  pointer from `dlsym` to a function that needs more, takes `...`, returns a reference, or takes or returns a class by
  value, `long double` or `__int128` ends the program with a message.
- A loaded library cannot call back into the program: a function pointer holds a small number, not an address, so
  passing one (a Vulkan debug callback, a `qsort` comparison) crashes when the library calls it.
- Memory from a loaded library's `malloc` must go back to that library's `free`; the two heaps are separate.
- `fork` does not go through glibc: in the child, use loaded libraries only after `exec`.
- Exit handlers that a loaded library registers do not run, and glibc's `stdout` is not flushed at exit.
