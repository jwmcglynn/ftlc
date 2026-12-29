#!/bin/sh
# dl_library.sh <ftlc>: a program linked with -ldl can load shared libraries, as with other compilers
set -e
ftlc=$1
[ "$(uname)" = Linux ] && ls /lib64/ld-linux-x86-64.so.2 /lib/ld-linux-aarch64.so.1 2> /dev/null | grep -q . \
    || { echo "skipped: Linux with glibc only"; exit 0; }
tests=$(cd "$(dirname "$0")/.." && pwd)
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
cd "$dir"
cat > loads.c <<'E'
#include <dlfcn.h>
int main(void) { return !dlopen("libm.so.6", RTLD_NOW); }
E
# expect <0: loads, 1: does not> <arguments>...
expect() {
    want=$1
    shift
    "$ftlc" "$@" -o loads
    got=0
    ./loads || got=$?
    [ $got = $want ] || { echo "$*: exit status $got, expected $want"; exit 1; }
}
"$ftlc" -c loads.c -o loads.o
expect 0 loads.c -ldl
expect 0 loads.o -ldl
expect 0 loads.o -Wl,-ldl
expect 0 loads.o -fdlopen
expect 1 loads.o
expect 1 loads.o -static -ldl
expect 1 loads.o -static-pie -ldl
expect 1 loads.o -fno-dlopen -ldl
"$ftlc" -c loads.c -ldl -o loads.o
expect 1 loads.o
"$ftlc" -c loads.c -fdlopen -o loads.o
expect 0 loads.o
expect 1 loads.o -static
expect 1 loads.o -fno-dlopen
# The system's library creates the threads of such a program.
expect 0 "$tests/regressions/thread_own_stack.c" -ldl
echo pass
