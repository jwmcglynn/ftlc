#!/bin/sh
# usage: alloca_checks.sh <ftlc>. The stack protector covers functions that call alloca (x86-64 only), and an alignment
# that is not a power of two is an error.
set -eu
cc=$1
t=$(mktemp -d); trap 'rm -rf "$t"' EXIT
cat > "$t/a.cpp" <<'S'
#include <cstdlib>
#include <cstring>
[[gnu::noinline]] int fill(unsigned long size, unsigned long written) {
    char* p = static_cast<char*>(__builtin_alloca(size));
    for (unsigned long i = 0; i < written; ++i) static_cast<volatile char*>(p)[i] = 'x';
    return p[0];
}
int main(int argc, char** argv) { return fill(32, std::strtoul(argv[1], nullptr, 10)) == 'x' ? 0 : 1; }
S
"$cc" -O2 -fstack-protector-strong "$t/a.cpp" -o "$t/a"
"$t/a" 32
if [ "$(uname -m)" = x86_64 ]; then
    # a protected function reports the overflow, instead of returning to an overwritten address
    "$t/a" 64 2> "$t/err" && { echo "the overflow was not noticed"; exit 1; }
    grep -qi 'stack smashing' "$t/err" || { echo "the overflow was not reported"; exit 1; }
fi
echo 'void* f(unsigned long n) { return __builtin_alloca_with_align(n, 192); }' > "$t/b.cpp"
if "$cc" -c "$t/b.cpp" -o "$t/b.o" 2> "$t/err"; then echo "a bad alignment was accepted"; exit 1; fi
grep -q 'power of two' "$t/err"
echo pass
