#!/bin/sh
# diagnostics.sh <ftlc>: errors that the compiler has to report, at the place where they are
set -e
ftlc=$1
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
cd "$dir"
export FTLC_NOCACHE=1

# fails <text>...: the program does not compile, and the message has each text
fails() {
    if "$ftlc" -std=c++23 $level program.cpp -o program > log 2>&1; then
        echo "compiled, but expected: $1"
        exit 1
    fi
    for text in "$@"; do
        grep -qF "$text" log || { cat log; echo "missing: $text"; exit 1; }
    done
}

# The optimizer runs before the compiler knows that a function is missing
cat > program.cpp <<'E'
void gone(int* p);

static void user(int* p) {
    if (p) gone(p);
}
int main(int c, char**) { user(&c); }
E
for level in -O0 -O3; do
    fails "program.cpp:1:6: error: 'gone(int*)' is declared but never defined" "4 │     if (p) gone(p);" "used here, in 'user(int*)'"
done

level=-O0
for type in "const int" "const __int128" "const _Float16" "const std::string" "const std::vector<int>" \
    "const std::vector<std::vector<std::string>>" "const std::function<void()>" "const std::pair<int, int>" \
    "const Plain" "const NotConst" "const Plain&" "const std::string&" "const int&"; do
    cat > program.cpp <<E
#include <functional>
#include <string>
#include <utility>
#include <vector>
struct Plain { int v; };
struct NotConst { template <class T> NotConst& operator=(const T&) { return *this; } };
int main() {
    int i = 0, j = 1;
    std::remove_reference_t<$type> x{}, y{};
    std::pair<int&, $type> a(i, x), b(j, y);
    a = b;
}
E
    fails "program.cpp:11:"
done
echo pass
