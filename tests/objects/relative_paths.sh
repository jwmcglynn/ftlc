#!/bin/sh
# With -ffile-compilation-dir=. an object does not depend on the directory it was compiled in, and can be linked in any
# directory that holds the same headers at the same relative paths. Usage: relative_paths.sh <ftlc>
set -eu
cc=$1; t=$(mktemp -d); trap 'rm -rf "$t"' EXIT
export FTLC_NOCACHE=1
make_tree() {
    mkdir -p "$1/src/sub" "$1/inc/lib" "$1/gen"
    echo '#pragma once
#include "lib/b.h"
inline const char* header_file() { return __FILE__; }' > "$1/inc/lib/a.h"
    echo '#pragma once
#include "sibling.h"
int two();' > "$1/inc/lib/b.h"
    echo '#pragma once
enum { sibling = 3 };' > "$1/inc/lib/sibling.h"
    echo '#define FORCED 4' > "$1/gen/forced.h"
    echo '#define FORCED_HERE 6
inline const char* forced_file() { return __FILE__; }' > "$1/gen/here.h"
    mkdir "$1/src/gen"; echo '#error a forced header is not looked up next to the source file' > "$1/src/gen/here.h"
    ln -s "$1" "$1-link"
    echo '#include <lib/a.h>
#include "sub/local.h"
#include <cstring>
int main() {
    return two() + sibling + FORCED + FORCED_HERE + local == 20 && !std::strcmp(forced_file(), "gen/here.h")
        && !std::strcmp(header_file(), "inc/lib/a.h")
        && !std::strcmp(__FILE__, "src/one.cpp") ? 0 : 1;
}' > "$1/src/one.cpp"
    echo 'enum { local = 5 };' > "$1/src/sub/local.h"
    echo '#include <lib/b.h>
int two() { return 2; }' > "$1/src/two.cpp"
}
for d in a b c; do make_tree "$t/$d"; done
for d in a b; do
    for f in one two; do
        # one directory is given as an absolute path through a symbolic link; one forced header is in the search path
        # and the other is named from the current directory
        (cd "$t/$d" && "$cc" -std=c++20 -ffile-compilation-dir=. -Iinc -isystem "$t/$d-link/gen" \
            -include forced.h -include gen/here.h -c src/$f.cpp -o $f.o)
    done
done
cmp "$t/a/one.o" "$t/b/one.o"; cmp "$t/a/two.o" "$t/b/two.o"
if grep -q "${t##*/}" "$t/a/one.o"; then echo "the object holds an absolute path"; exit 1; fi
mv "$t/a/one.o" "$t/a/two.o" "$t/c/"; rm -rf "$t/a" "$t/b" "$t/a-link" "$t/b-link"
for o in -O0 -O3; do
    (cd "$t/c" && "$cc" $o one.o two.o -o "p$o" && "./p$o")
done
# a changed header is still noticed
echo 'enum { more = 1 };' >> "$t/c/inc/lib/sibling.h"
if (cd "$t/c" && "$cc" one.o two.o -o p) 2> "$t/log"; then echo "a changed header was not noticed"; exit 1; fi
grep -q 'changed after' "$t/log"
echo pass
