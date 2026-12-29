#!/bin/sh
# archive_members.sh <ftlc>: the link takes the archive members that a program needs, and only these. Functions of one
# name are told apart by the exact types of their parameters and by their qualifiers.
set -e
ftlc=$1
dir=$(mktemp -d)
trap 'rm -rf "$dir"' EXIT
cd "$dir"
export FTLC_NOCACHE=1

cat > two.h <<'E'
#pragma once
template <class T> struct Box { T t; };
template <class T> struct Bag { T t; };
template <template <class> class C> struct Of { C<int> c; };
typedef enum { G } GlobalP;
typedef enum { H } GlobalQ;
int global_enum(GlobalP);
int global_enum(GlobalQ);
namespace x { struct Token { enum Kind { X }; }; }
#include "token.h"
typedef struct { int a; } PlainStructP;
typedef struct { int b; } PlainStructQ;
int unnamed_struct(PlainStructP&);
int unnamed_struct(PlainStructQ&);
namespace n {
enum class P : unsigned char { A };
enum class Q : unsigned char { A };
int scoped_enum(P);
int scoped_enum(Q);
typedef enum { V } PlainP;
typedef enum { W } PlainQ;
int unnamed_enum(PlainP);
int unnamed_enum(PlainQ);
namespace a { struct Options {}; }
namespace b { struct Options {}; }
int space(const a::Options&);
int space(const b::Options&);
struct A { struct Options { int get() const; }; };
struct B { struct Options { int get() const; }; };
int outer(A::Options*);
int outer(B::Options*);
int pointer(void (*)(int));
int pointer(void (*)(long));
int pointee(int*);
int pointee(const int*);
int instance(Of<Box>&);
int instance(Of<Bag>&);
struct S {
    int constant();
    int constant() const;
    int reference() &;
    int reference() &&;
};
}
E
cat > token.h <<'E'
#pragma once
template <class T> struct Holder { T t; };
namespace c {
struct Token { enum Kind { C }; };
int member_enum(Token::Kind);
int member_enum_argument(Holder<Token::Kind>&);
}
E
# sees only this header, where the enumeration is the first of its name
cat > c.cpp <<'E'
#include "token.h"
int c::member_enum(Token::Kind) { return 3; }
int c::member_enum_argument(Holder<Token::Kind>&) { return 3; }
E
cat > p.cpp <<'E'
#include "two.h"
int global_enum(GlobalP) { return 1; }
int unnamed_struct(PlainStructP&) { return 1; }
namespace n {
int scoped_enum(P) { return 1; }
int unnamed_enum(PlainP) { return 1; }
int space(const a::Options&) { return 1; }
int A::Options::get() const { return 1; }
int outer(A::Options*) { return 1; }
int pointer(void (*)(int)) { return 1; }
int pointee(int*) { return 1; }
int instance(Of<Box>&) { return 1; }
int S::constant() { return 1; }
int S::reference() & { return 1; }
}
E
cat > q.cpp <<'E'
#include "two.h"
struct Before {};
Of<Bag> counted_before;
enum { shifts_the_counters };
int global_enum(GlobalQ) { return 2; }
int unnamed_struct(PlainStructQ&) { return 2; }
namespace n {
int scoped_enum(Q) { return 2; }
int unnamed_enum(PlainQ) { return 2; }
int space(const b::Options&) { return 2; }
int B::Options::get() const { return 2; }
int outer(B::Options*) { return 2; }
int pointer(void (*)(long)) { return 2; }
int pointee(const int*) { return 2; }
int instance(Of<Bag>&) { return 2; }
int S::constant() const { return 2; }
int S::reference() && { return 2; }
}
E
cat > other_main.cpp <<'E'
int main() { return 9; }
E
# one program for each pair, so that no other function brings the second member
n=0
while read -r uses; do
    n=$((n + 1))
    printf '#include "two.h"\nusing namespace n;\nint main() { %s }\n' "$uses" > main$n.cpp
done <<'E'
return scoped_enum(P::A) + scoped_enum(Q::A) != 3;
return unnamed_enum(V) + unnamed_enum(W) != 3;
return space(a::Options()) + space(b::Options()) != 3;
return A::Options().get() + B::Options().get() != 3;
return outer((A::Options*)nullptr) + outer((B::Options*)nullptr) != 3;
return pointer((void (*)(int))nullptr) + pointer((void (*)(long))nullptr) != 3;
int i = 0; const int c = 0; return pointee(&i) + pointee(&c) != 3;
Of<Box> x; Of<Bag> y; return instance(x) + instance(y) != 3;
S s; const S c; return s.constant() + c.constant() != 3;
S s; return s.reference() + S().reference() != 3;
return global_enum(G) + global_enum(H) != 3;
PlainStructP x; PlainStructQ y; return unnamed_struct(x) + unnamed_struct(y) != 3;
return c::member_enum(c::Token::C) != 3;
Holder<c::Token::Kind> h; return c::member_enum_argument(h) != 3;
E
for f in p q c other_main; do "$ftlc" -std=c++20 -c $f.cpp -o $f.o; done

# a thin archive, which names its members: a header of 60 characters for the names, and one for each member
thin() {
    archive=$1
    shift
    names= at=0 entries=
    for m in "$@"; do
        entries="$entries$(printf '%-16s%-12s%-6s%-6s%-8s%-10s`' "/$at" 0 0 0 644 0)
"
        names="$names$m/
"
        at=$((at + ${#m} + 2))
    done
    [ $((at % 2)) = 0 ] || names="$names
" at=$((at + 1))
    { printf '!<thin>\n%-48s%-10s`\n' // $at; printf %s "$names$entries"; } > "$archive"
}
thin lib.a p.o q.o c.o other_main.o
failed=0
for k in $(seq $n); do
    "$ftlc" -std=c++20 -c main$k.cpp -o main.o
    { "$ftlc" main.o lib.a -o program 2> errors && ./program; } || { sed -n '3s/^/failed: /p' main$k.cpp; grep -m1 error errors || true; failed=1; }
done
[ $failed = 0 ]

# The first member that has a function is enough: a later one, which defines it too, is not taken.
cat > late.h <<'E'
int g1();
int g2();
inline int both() { return g1() + g2(); }
E
printf '#include "late.h"\nint main() { return both() != 3; }\n' > late.cpp
printf 'int g1() { return 1; }\nint g2() { return 2; }\n' > g.cpp
printf 'int g2() { return 5; }\nint unrelated() { return 6; }\n' > fake.cpp
for f in late g fake; do "$ftlc" -std=c++20 -c $f.cpp -o $f.o; done
thin twice.a g.o fake.o
"$ftlc" late.o twice.a -o program
./program

# A file can define members and functions by instantiating templates.
cat > made.h <<'E'
#pragma once
template <class T> struct Made {
    int get() const;
    void set(const T& t);
    struct Inner { int twice() const; T t; };
    static int count;
    T t;
};
template <class T> int free_function(T);
extern template struct Made<int>;
extern template int free_function(int);
E
cat > made.cpp <<'E'
#include "made.h"
template <class T> int Made<T>::get() const { return t; }
template <class T> void Made<T>::set(const T& v) { t = v, ++count; }
template <class T> int Made<T>::Inner::twice() const { return 2 * t; }
template <class T> int Made<T>::count = 0;
template <class T> int free_function(T t) { return t + 1; }
template struct Made<int>;
template int free_function(int);
E
bodies='m.set(4); return m.t != 4|m.t = 4; return m.get() != 4|return free_function(4) != 5|Made<int>::Inner i{4}; return i.twice() != 8|return Made<int>::count != 0'
"$ftlc" -std=c++20 -c made.cpp -o made.o
thin made.a made.o
old=$IFS
IFS='|'
for body in $bodies; do
    IFS=$old
    printf '#include "made.h"\nint main() { Made<int> m{}; %s; }\n' "$body" > user.cpp
    "$ftlc" -std=c++20 -c user.cpp -o user.o
    "$ftlc" user.o made.a -o program
    ./program
done

# members that a program needs only for the address of a function are found at once
echo 'void by_address(int* p) { *p += 1; }' > address.c
echo 'void by_address(int*); void (*pick(void))(int*) { return by_address; }' > pick.c
echo 'void (*pick(void))(int*); int main(void) { int i = 0; pick()(&i); return i != 1; }' > main.c
for f in address pick main; do "$ftlc" -c $f.c -o $f.o; done
thin address.a address.o pick.o
"$ftlc" -v main.o address.a -o address 2> log
./address
if grep -q "compiles again" log; then echo "the address of a function did not count as a use"; exit 1; fi
echo pass
