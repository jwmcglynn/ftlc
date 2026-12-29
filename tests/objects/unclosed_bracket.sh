#!/bin/sh
# unclosed_bracket.sh <ftlc>: a C file that ends within a bracket is an error, also when another file has the same structure
set -e
cc=$1
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
cd "$dir"
export FTLC_NOCACHE=1
echo 'struct S { int a; }; typedef struct S S; int main(void) { S s = {0}; return s.a; }' > a.c
for end in 'typedef struct {' 'typedef int (*F)(' 'typedef struct S { int a; } T, U[' 'struct T {'; do
    printf 'struct S { int a; }; typedef struct S S; S s;\n%s' "$end" > b.c
    for order in "a.c b.c" "b.c a.c"; do
        code=0
        "$cc" $order -o bad 2> log || code=$?
        [ $code = 1 ] || { echo "$order with '$end': exit code $code"; exit 1; }
        grep -q "error:" log
    done
done
echo pass
