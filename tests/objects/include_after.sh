#!/bin/sh
# include_after.sh <ftlc>: folders of -idirafter come after the compiler's own headers.
set -e
ftlc=$1
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
cd "$dir"
export FTLC_NOCACHE=1
mkdir after
echo '#error "after/stdio.h replaced the standard header"' > after/stdio.h
echo '#include <stdio.h>' > after/window.h
echo '#include <window.h>' > main.c
echo 'int main(void) { return printf("") ; }' >> main.c
"$ftlc" main.c -idirafter after -o one && ./one
"$ftlc" -c main.c -idirafterafter -o main.o && "$ftlc" main.o -o two && ./two
echo 'int other(void) { return 0; }' > other.c
"$ftlc" main.c other.c -idirafter after -o three && ./three
# A folder of -I does replace it.
if "$ftlc" main.c -I after -o four 2> /dev/null; then echo "-I did not replace the header"; exit 1; fi
echo passed
