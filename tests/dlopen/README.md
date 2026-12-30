# Shared library cases

Each file here is a complete program for x86-64 or arm64 Linux with glibc. Build it with `-fdlopen` at `-O0` and `-O3`; it must
exit with status 0. The programs load only the system's own libraries. `callbacks.cpp` also runs on macOS, alone and in a
program that links a shared library.
