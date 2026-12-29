#!/bin/sh
# With -fembed-headers objects carry their headers, so the link needs no other file. Usage: embedded_headers.sh <ftlc>
set -eu
cc=$1; t=$(mktemp -d); trap 'rm -rf "$t"' EXIT
export FTLC_NOCACHE=1
cd "$t"; mkdir -p src inc/sub out/_virtual_includes/lib/lib data
echo '#pragma once
#include "sub/../sub/b.h"
#if __has_include("only_seen.h") && !__has_include("not_there.h")
enum { seen = 1 };
#endif
#ifdef NOT_DEFINED
#include "only_seen.h"
#endif
inline const char* header_file() { return __FILE__; }' > inc/a.h
echo '#pragma once
struct B { int v = 2; };' > inc/sub/b.h
echo '#error only looked for' > inc/only_seen.h
# one header under two names, as Bazel makes them
echo '#pragma once
struct Once { int v = 3; };' > src/once.h
ln -s "$t/src/once.h" out/_virtual_includes/lib/lib/once.h
printf 7 > data/seven.txt
echo '#define FORCED 4' > inc/forced.h
echo '#include "a.h"
#include <sub/b.h>
#include "once.h"
#include <lib/once.h>
#include <cstring>
int other();
static const char text[] = {
#embed "seven.txt"
};
int main() {
    return B().v + Once().v + seen + FORCED + other() + text[0] == 2 + 3 + 1 + 4 + 5 + 55
        && !std::strcmp(header_file(), "inc/a.h") ? 0 : 1;
}' > src/main.cpp
echo '#include <lib/once.h>
#include "a.h"
int other() { return B().v + Once().v; }' > src/other.cpp
echo 'int undefined_function(); int unused() { return undefined_function(); }' > src/unused.cpp
f="-std=c++20 -ffile-compilation-dir=. -Isrc -Iinc -Iout/_virtual_includes/lib --embed-dir=data -include inc/forced.h"
for s in main other unused; do "$cc" $f -fembed-headers -c src/$s.cpp -o $s.o; done
"$cc" $f -c src/other.cpp -o other_plain.o
cp -r src src2; cp -r inc inc2; cp -r out out2; cp -r data data2
# with the files changed or gone the link gives the same program
# (each program has the same name, which the signature of a macOS program holds)
mkdir p1 p2 p3
for o in -O0 -O3; do "$cc" $o main.o other.o -o p1/p$o; ./p1/p$o; done
echo '#error changed' > inc/sub/b.h
for o in -O0 -O3; do "$cc" $o main.o other.o -o p2/p$o; cmp p1/p$o p2/p$o; done
rm -rf src inc out data
for o in -O0 -O3; do "$cc" $o main.o other.o -o p3/p$o; cmp p1/p$o p3/p$o; done
# members between --start-lib and --end-lib are linked when needed
"$cc" main.o -Wl,--start-lib unused.o other.o -Wl,--end-lib -o lib; ./lib
"$cc" -Wl,--start-lib unused.o main.o other.o -Wl,--end-lib -o lib; ./lib
"$cc" ar rcsD objects.a unused.o other.o; "$cc" main.o objects.a -o lib; ./lib
"$cc" ar rcsD empty.a; "$cc" main.o empty.a objects.a -o lib; ./lib
if "$cc" main.o other.o -Wl,--end-lib -o bad 2> log; then echo "--end-lib alone was accepted"; exit 1; fi
grep -q 'start-lib' log
# an object without its headers can join while they are there
mv src2 src; mv inc2 inc; mv out2 out; mv data2 data
"$cc" main.o other_plain.o -o mixed; ./mixed
# two objects that saw different versions of a header
echo 'struct More {};' >> inc/sub/b.h
"$cc" $f -fembed-headers -c src/other.cpp -o other2.o
if "$cc" main.o other2.o -o bad 2> log; then echo "two versions of a header were accepted"; exit 1; fi
grep -q "with another 'inc/sub/b.h'" log
# the same, when the object without headers comes first or last
"$cc" $f -c src/other.cpp -o other_plain2.o
for order in "other_plain2.o main.o" "main.o other_plain2.o"; do
    if "$cc" $order -o bad 2> log; then echo "a header that changed was accepted: $order"; exit 1; fi
    grep -Eq "sub/b.h' (than|changed after)" log
done
echo "embedded headers: ok"
