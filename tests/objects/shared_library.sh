#!/bin/sh
# shared_library.sh <ftlc>: macOS programs linked against shared libraries that clang built, and against the system's:
# calls of every shape, callbacks, variables, search paths and the errors for what is missing.
set -e
ftlc=$1
[ "$(uname)" = Darwin ] || { echo "skipped: not macOS"; exit 0; }
apple=$(cd "$(dirname "$0")/../.." && pwd)/apple
tests=$(cd "$(dirname "$0")/../dlopen" && pwd)
dir=$(cd "$(mktemp -d)" && pwd -P)
trap 'rm -rf "$dir"' EXIT
cd "$dir"
export FTLC_NOCACHE=1
mkdir lib moved plain

cat > lib.h <<'E'
#pragma once
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#else
#include <stdbool.h>
#endif
typedef struct { double x, y; } Point;
typedef struct { float r, g, b, a; } Color;
typedef struct { long a, b; } Pair;
typedef struct { int a; char b; } Small;
typedef struct { long v[5]; } Big;
typedef struct { short a, b, c; } Six;
typedef int (*Compare)(const void*, const void*);
typedef void (*Visit)(void* context, int n, const char* name);
typedef double (*Mix)(int, double, float, bool, signed char, unsigned short);
typedef Point (*Turn)(Point, void*);
typedef Big (*Grow)(Big, int);
typedef Small (*Shrink)(Small, Color);
typedef long (*Many)(int, int, int, int, int, int, int, int, char, short, int, long, bool);
typedef bool (*Test)(int);
typedef int (*Plain)(int);
typedef Plain (*Choose)(Plain, int);
typedef struct { Visit visit; void* context; } Callback;
typedef struct Table { int size; Plain call; struct { Test test; } in; const struct Table* next; } Table;

int add(int a, int b);
double sum_double(double, float, int, double);
long many_ints(int, int, int, int, int, int, int, int, char, short, int, long, bool, unsigned char);
double many_floats(double, double, double, double, double, double, double, double, float, float, double, int);
bool is_even(int);
signed char negative(signed char);
unsigned short wide(unsigned short);
float half(float);
Point swap_point(Point);
Color mix_color(Color, Color, Color);
Pair pair_of(long, long);
Pair pair_late(int, int, int, int, int, int, int, Pair);
Small small_of(Small, int);
Big big_of(Big, int);
Six six_of(Six);
int format(char* out, size_t n, const char* f, ...);
double total(int n, ...);
void sort_ints(int* v, size_t n, Compare);
int each(int n, Visit, void* context);
double call_mix(Mix);
Point call_turn(Turn, Point, void*);
Big call_grow(Grow, Big);
Small call_shrink(Shrink);
long call_many(Many);
int call_test(Test, int);
void keep(Plain);
Plain kept(void);
int same(Plain);
bool is_null(Plain);
Plain library_function(int which);
Plain call_choose(Choose, Plain, int);
int by_value(Callback, int n);
int by_pointer(const Table*);
void fill(Table*);
int on_thread(Visit, void* context);
void* duplicate(const char*);
void release(void*);
extern int counter;
extern const char* const library_name;
extern Point origin;
extern const int numbers[4];
extern Plain hook;
int defined_twice(void);
int calls_defined_twice(void);
#ifdef __cplusplus
}
#endif
E
cat > lib.c <<'E'
#include "lib.h"
#include <pthread.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int add(int a, int b) { return a + b; }
double sum_double(double a, float b, int c, double d) { return a + 2 * b + 3 * c + 4 * d; }
long many_ints(int a, int b, int c, int d, int e, int f, int g, int h, char i, short j, int k, long l, bool m, unsigned char n) {
    long v[] = {a, b, c, d, e, f, g, h, i, j, k, l, m, n}, r = 0;
    for (int q = 0; q < 14; ++q) r = r * 3 + v[q];
    return r;
}
double many_floats(double a, double b, double c, double d, double e, double f, double g, double h, float i, float j, double k, int l) {
    return a + b * 2 + c * 3 + d * 4 + e * 5 + f * 6 + g * 7 + h * 8 + i * 9 + j * 10 + k * 11 + l * 12;
}
bool is_even(int n) { return n % 2 == 0; }
signed char negative(signed char c) { return -c; }
unsigned short wide(unsigned short v) { return v + 1; }
float half(float f) { return f / 2; }
Point swap_point(Point p) { return (Point){p.y, p.x}; }
Color mix_color(Color a, Color b, Color c) { return (Color){a.r + c.r, a.g + c.g, b.b + c.b, b.a + c.a}; }
Pair pair_of(long a, long b) { return (Pair){b, a}; }
Pair pair_late(int a, int b, int c, int d, int e, int f, int g, Pair p) { return (Pair){p.a + a + g, p.b + b + c + d + e + f}; }
Small small_of(Small s, int n) { return (Small){s.a + n, s.b + 1}; }
Big big_of(Big b, int n) { for (int k = 0; k < 5; ++k) b.v[k] += n; return b; }
Six six_of(Six s) { return (Six){s.c, s.b, s.a}; }
int format(char* out, size_t n, const char* f, ...) {
    va_list ap;
    va_start(ap, f);
    int r = vsnprintf(out, n, f, ap);
    va_end(ap);
    return r;
}
double total(int n, ...) {
    va_list ap;
    double r = 0;
    va_start(ap, n);
    while (n--) r += va_arg(ap, double);
    va_end(ap);
    return r;
}
void sort_ints(int* v, size_t n, Compare c) { qsort(v, n, sizeof *v, c); }
int each(int n, Visit f, void* context) {
    static const char* const names[] = {"zero", "one", "two"};
    if (!f) return -1;
    for (int k = 0; k < n; ++k) f(context, k, names[k % 3]);
    return n;
}
double call_mix(Mix f) { return f(-3, 0.5, 0.25f, true, -5, 65535); }
Point call_turn(Turn f, Point p, void* c) { return f(p, c); }
Big call_grow(Grow f, Big b) { return f(b, 7); }
Small call_shrink(Shrink f) { return f((Small){100, 'x'}, (Color){1, 2, 3, 4}); }
long call_many(Many f) { return f(1, 2, 3, 4, 5, 6, 7, 8, -9, -10, -11, 1L << 40, true); }
int call_test(Test f, int n) { int r = 0; for (int k = 0; k < n; ++k) r += f(k); return r; }
static Plain the_kept;
void keep(Plain f) { the_kept = f; }
Plain kept(void) { return the_kept; }
int same(Plain f) { return f == the_kept; }
bool is_null(Plain f) { return !f; }
static int triple(int n) { return 3 * n; }
static int square(int n) { return n * n; }
Plain library_function(int which) { return which == 0 ? NULL : which == 1 ? triple : square; }
Plain call_choose(Choose f, Plain p, int n) { return f(p, n); }
int by_value(Callback c, int n) { return each(n, c.visit, c.context); }
int by_pointer(const Table* t) { return t->call(t->size) + (t->in.test ? t->in.test(t->size) : 1000); }
void fill(Table* t) { t->size = 9, t->call = square, t->in.test = is_even, t->next = NULL; }
struct Job { Visit f; void* context; };
static void* run(void* p) { struct Job* j = p; j->f(j->context, 42, "thread"); return NULL; }
int on_thread(Visit f, void* context) {
    struct Job j = {f, context};
    pthread_t t;
    return pthread_create(&t, NULL, run, &j) || pthread_join(t, NULL);
}
void* duplicate(const char* s) { return strdup(s); }
void release(void* p) { free(p); }
int counter = 5;
const char* const library_name = "the library";
Point origin = {1.5, -2.5};
const int numbers[4] = {4, 3, 2, 1};
Plain hook = triple;
int defined_twice(void) { return 2; }
int calls_defined_twice(void) { return defined_twice(); }
int puts(const char* s) { (void)s; return 12345; }
E
clang -O1 -dynamiclib lib.c -install_name @rpath/libshapes.dylib -o lib/libshapes.dylib

cat > calls.cpp <<'E'
#include "lib.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
static int failed;
#define CHECK(x) ((x) ? (void)0 : (void)(printf("line %d: %s\n", __LINE__, #x), failed = 1))
static thread_local std::string per_thread = "fresh";
static int descending(const void* a, const void* b) { return *(const int*)b - *(const int*)a; }
static void collect(void* to, int n, const char* name) {
    per_thread += name;
    static_cast<std::vector<std::string>*>(to)->push_back(name + std::to_string(n) + (per_thread.starts_with("fresh") ? "" : "!"));
}
static double mix(int a, double b, float c, bool d, signed char e, unsigned short f) { return a + b + c + d + e + f; }
static Point turn(Point p, void* by) { return {p.x * *(int*)by, -p.y}; }
static Big grow(Big b, int n) { for (long& v : b.v) v *= n; return b; }
static Small shrink(Small s, Color c) { return {s.a - int(c.a), char(s.b + int(c.r))}; }
static long many(int a, int b, int c, int d, int e, int f, int g, int h, char i, short j, int k, long l, bool m) {
    return a + b + c + d + e + f + g + h + i + j + k + l + m;
}
static bool odd(int n) { return n & 1; }
static int twice(int n) { return 2 * n; }
static int minus(int n) { return -n; }
static Plain choose(Plain p, int n) { return n ? p : &twice; }
int defined_twice() { return 1; }
static const Table constant = {6, twice, {odd}, nullptr};
static Point* const where = &origin;
struct Base { virtual int run(int n) { return n; } virtual ~Base() = default; };
struct Derived : Base { int run(int n) override { return add(n, 1); } };
int main() {
    CHECK(add(2, 3) == 5);
    CHECK(sum_double(1, 2, 3, 4) == 30);
    long v[] = {1, -2, 3, 4, 5, 6, 7, 8, -9, -10, 11, 1L << 35, 1, 200}, want = 0;
    for (long x : v) want = want * 3 + x;
    CHECK(many_ints(1, -2, 3, 4, 5, 6, 7, 8, -9, -10, 11, 1L << 35, true, 200) == want);
    CHECK(many_floats(1, 1, 1, 1, 1, 1, 1, 1, 2, 3, 4, 5) == 36 + 18 + 30 + 44 + 60);
    CHECK(is_even(4) && !is_even(5));
    CHECK(negative(5) == -5 && negative(-128) == -128);
    CHECK(wide(65534) == 65535 && wide(65535) == 0);
    CHECK(half(3) == 1.5f);
    Point p = swap_point({1, 2});
    CHECK(p.x == 2 && p.y == 1);
    Color c = mix_color({1, 2, 3, 4}, {5, 6, 7, 8}, {10, 20, 30, 40});
    CHECK(c.r == 11 && c.g == 22 && c.b == 37 && c.a == 48);
    Pair q = pair_of(1, 2);
    CHECK(q.a == 2 && q.b == 1);
    q = pair_late(1, 2, 3, 4, 5, 6, 7, {100, 200});
    CHECK(q.a == 108 && q.b == 220);
    Small s = small_of({7, 'a'}, 3);
    CHECK(s.a == 10 && s.b == 'b');
    Big b = big_of({{1, 2, 3, 4, 5}}, 10);
    CHECK(b.v[0] == 11 && b.v[4] == 15);
    Six six = six_of({1, 2, 3});
    CHECK(six.a == 3 && six.b == 2 && six.c == 1);
    char text[100];
    CHECK(format(text, sizeof text, "%d %s %.2f %c %ld %hd", -1, "two", 3.5f, 'x', 1L << 40, short(-7)) == 31 - 1);
    CHECK(!strcmp(text, "-1 two 3.50 x 1099511627776 -7"));
    CHECK(format(text, sizeof text, "none") == 4 && !strcmp(text, "none"));
    CHECK(total(10, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0, 9.0, 10.0) == 55);

    int ints[] = {3, 1, 4, 1, 5};
    sort_ints(ints, 5, descending);
    CHECK(ints[0] == 5 && ints[1] == 4 && ints[4] == 1);
    sort_ints(ints, 5, [](const void* a, const void* b) { return *(const int*)a - *(const int*)b; });
    CHECK(ints[0] == 1 && ints[4] == 5);
    std::vector<std::string> got;
    CHECK(each(2, collect, &got) == 2 && got.size() == 2 && got[1] == "one1");
    CHECK(each(2, nullptr, &got) == -1);
    CHECK(per_thread == "freshzeroone");
    CHECK(on_thread(collect, &got) == 0 && got.back() == "thread42");
    CHECK(per_thread == "freshzeroone");
    CHECK(call_mix(mix) == -3 + 0.5 + 0.25 + 1 - 5 + 65535);
    int by = 3;
    p = call_turn(turn, {2, 5}, &by);
    CHECK(p.x == 6 && p.y == -5);
    b = call_grow(grow, {{1, 2, 3, 4, 5}});
    CHECK(b.v[0] == 7 && b.v[4] == 35);
    s = call_shrink(shrink);
    CHECK(s.a == 96 && s.b == 'y');
    CHECK(call_many(many) == 36 - 30 + (1L << 40) + 1);
    CHECK(call_test(odd, 9) == 4);

    CHECK(is_null(nullptr) && !is_null(twice));
    CHECK(!is_null(reinterpret_cast<Plain>(library_function)));
    unsigned (*volatile sum)(unsigned, unsigned) = reinterpret_cast<unsigned (*)(unsigned, unsigned)>(add);
    CHECK(sum(2, 3) == 5);
    keep(twice);
    CHECK(same(twice) && !same(minus) && !same(nullptr));
    CHECK(kept() == twice && kept()(4) == 8);
    Plain f = minus;
    keep(f);
    CHECK(kept() == minus && kept() != twice && same(f));
    CHECK(library_function(0) == nullptr);
    CHECK(library_function(1)(5) == 15 && library_function(2)(5) == 25);
    CHECK(library_function(1) == library_function(1) && library_function(1) != library_function(2));
    keep(library_function(2));
    CHECK(same(library_function(2)) && kept()(6) == 36);
    keep(nullptr);
    CHECK(!kept());
    CHECK(call_choose(choose, minus, 1)(3) == -3 && call_choose(choose, minus, 0)(3) == 6);
    CHECK(call_choose(choose, library_function(2), 1)(3) == 9);
    got.clear();
    CHECK(by_value({collect, &got}, 3) == 3 && got.size() == 3 && got[2] == "two2");
    Table t = {5, minus, {nullptr}, nullptr};
    CHECK(by_pointer(&t) == -5 + 1000 && t.call(2) == -2);
    CHECK(by_pointer(&constant) == 12);
    fill(&t);
    CHECK(t.size == 9 && t.call(4) == 16 && t.in.test(4) && !t.in.test(5));

    CHECK(counter == 5);
    counter = 8;
    CHECK(counter == 8 && *&counter == 8);
    CHECK(!strcmp(library_name, "the library"));
    CHECK(origin.x == 1.5 && where->y == -2.5);
    where->y = 9;
    CHECK(origin.y == 9);
    CHECK(numbers[0] == 4 && numbers[3] == 1);
    int all = 0;
    for (int n : numbers) all += n;
    CHECK(all == 10);
    CHECK(hook(5) == 15);

    CHECK(defined_twice() == 1);
    CHECK(calls_defined_twice() == 2);
    CHECK(puts("puts of FTLC's own library") != 12345);
    char* copy = static_cast<char*>(duplicate("of the library's heap"));
    CHECK(!strcmp(copy, "of the library's heap"));
    release(copy);
    Plain through = library_function(1);
    std::vector<int> n{1, 2, 3};
    std::transform(n.begin(), n.end(), n.begin(), through);
    CHECK(n[2] == 9);
    int (*volatile adder)(int, int) = add;
    CHECK(adder(4, 5) == 9);
    Derived d;
    Base* volatile base = &d;
    CHECK(base->run(1) == 2);
    if (!failed) std::puts("passed");
    return failed;
}
E
cat > calls_c.c <<'E'
#include "lib.h"
#include <stdio.h>
#include <string.h>
static int failed;
#define CHECK(x) ((x) ? (void)0 : (void)(printf("line %d: %s\n", __LINE__, #x), failed = 1))
static int up(const void* a, const void* b) { return *(const int*)a - *(const int*)b; }
static Point turn(Point p, void* by) { return (Point){p.x + *(int*)by, p.y}; }
static void visit(void* to, int n, const char* name) { *(int*)to += n; }
static int negate(int n) { return -n; }
int main(void) {
    char text[50];
    int v[] = {3, 1, 2}, by = 1, all = 0;
    Point p = call_turn(turn, swap_point((Point){1, 2}), &by);
    CHECK(p.x == 3 && p.y == 1);
    Big b = big_of((Big){{1}}, 1);
    CHECK(b.v[0] == 2 && b.v[4] == 1);
    sort_ints(v, 3, up);
    CHECK(v[0] == 1 && v[2] == 3);
    CHECK(format(text, 50, "%s %d %g", "a", 2, 0.5) == 7 && !strcmp(text, "a 2 0.5"));
    CHECK(by_value((Callback){visit, &all}, 4) == 4 && all == 6);
    static const Table t = {3, negate, {0}, 0};
    CHECK(by_pointer(&t) == 997);
    keep(negate);
    CHECK(kept() == negate && counter == 5 && numbers[1] == 3);
    return failed;
}
E
run() { "$@" > out 2>&1 || { echo "failed: $*"; cat out; exit 1; }; }
fails() {  # fails <text>... -- <command>: the command ends with an error that has all the texts
    : > want
    while [ "$1" != -- ]; do echo "$1" >> want; shift; done
    shift
    if "$@" > out 2>&1; then echo "no error: $*"; exit 1; fi
    while read -r text; do grep -qF -- "$text" out || { echo "no '$text' from: $*"; cat out; exit 1; }; done < want
}
works() { run codesign --verify --strict "$1"; run "$1"; }
lib=$dir/lib
for o in -O0 -O3; do
    for f in calls.cpp calls_c.c; do
        run "$ftlc" $o $f lib/libshapes.dylib -Wl,-rpath,"$lib" -o one && works ./one
        run "$ftlc" $o -c $f -o main.o
        run "$ftlc" main.o -L$lib -lshapes -rpath "$lib" -o objects && works ./objects
    done
    # through an archive whose member calls the library, with a C file in the same program
    printf '#include "lib.h"\nextern "C" int from_c(int);\nint inside() { return add(1, from_c(2)) == 44 && counter == 5 ? 0 : 1; }\n' > member.cpp
    printf '#include "lib.h"\nstatic int more(int n) { return n + 40; }\nint from_c(int n) { keep(more); return kept()(add(n, 1)); }\n' > member2.c
    printf 'int inside();\nint main() { return inside(); }\n' > uses.cpp
    for f in member.cpp member2.c uses.cpp; do run "$ftlc" $o -c $f -o ${f%.*}.o; done
    rm -f libmember.a && ar_input=$(printf '%s\n' member.o member2.o)
    { printf '!<arch>\n'
      for m in $ar_input; do
          size=$(($(wc -c < $m)))
          printf '%-16s%-12s%-6s%-6s%-8s%-10s`\n' "$m/" 0 0 0 644 $size; cat $m; [ $((size % 2)) = 0 ] || echo
      done; } > libmember.a
    run "$ftlc" uses.o -L. -lmember -Llib -lshapes -Wl,-rpath -Wl,"$lib" -o archive && works ./archive
done

# the search path of the library: several, relative to the program, and none
mkdir -p tree/bin tree/lib
cp lib/libshapes.dylib tree/lib
run "$ftlc" calls_c.c -Llib -lshapes -Xlinker -rpath -Xlinker /nonexistent -Wl,-rpath,@loader_path/../lib -o tree/bin/program
works tree/bin/program
run "$ftlc" calls_c.c -Llib -Wl,-lshapes -Wl,-rpath,@executable_path/../lib,-rpath,/nonexistent -o tree/bin/program
works tree/bin/program
otool -l tree/bin/program | grep -A2 LC_RPATH | grep path | awk '{print $2}' > out
printf '@executable_path/../lib\n/nonexistent\n' | cmp - out
otool -L tree/bin/program | grep -q '@rpath/libshapes.dylib'
long=$(printf '%0200d' 0)
set --
for k in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25; do set -- "$@" -rpath "/$long$k"; done
run "$ftlc" calls_c.c -Llib -lshapes "$@" -rpath "$lib" -o tree/bin/program
works tree/bin/program
# an install name that is a path, a library that re-exports another, a universal file, and the first library's function
clang -dynamiclib -DOTHER -x c - -install_name "$dir/plain/libfirst.dylib" -o plain/libfirst.dylib <<'E'
int add(int a, int b) { return a - b; }
int only_first(void) { return 11; }
E
clang -dynamiclib -x c /dev/null -install_name "$dir/plain/libumbrella.dylib" -Wl,-reexport_library,plain/libfirst.dylib -o plain/libumbrella.dylib
clang -arch arm64 -arch x86_64 -dynamiclib -x c - -install_name "$dir/plain/libboth.dylib" -o plain/libboth.dylib <<'E'
int only_both(void) { return 22; }
E
printf 'extern "C" int only_first(), only_both(), add(int, int);\nint main() { return only_first() + only_both() - add(35, 2); }\n' > order.cpp
run "$ftlc" order.cpp plain/libumbrella.dylib plain/libboth.dylib lib/libshapes.dylib -Wl,-rpath,"$lib" -o order && works ./order
if "$ftlc" order.cpp lib/libshapes.dylib plain/libumbrella.dylib plain/libboth.dylib -Wl,-rpath,"$lib" -o order && ./order; then
    echo "the second library's function was taken"; exit 1
fi

# errors: they name what is missing
printf 'extern "C" int nowhere(int);\nint main() { return nowhere(1); }\n' > nowhere.cpp
fails nowhere -- "$ftlc" nowhere.cpp lib/libshapes.dylib -o no
fails nowhere -- "$ftlc" nowhere.cpp -framework Foundation -o no
"$ftlc" -c nowhere.cpp -o nowhere.o
fails nowhere -- "$ftlc" nowhere.o -Llib -lshapes -o no
printf 'extern "C" int nowhere;\nint main() { return nowhere; }\n' > nowhere.cpp
fails nowhere -- "$ftlc" nowhere.cpp lib/libshapes.dylib -framework Foundation -o no
fails libmissing.dylib -- "$ftlc" order.cpp lib/libmissing.dylib -o no
fails -lmissing -- "$ftlc" order.cpp -Llib -lmissing -o no
fails NoSuchFramework -- "$ftlc" order.cpp -framework NoSuchFramework -o no
clang -arch x86_64 -dynamiclib -x c - -o plain/libintel.dylib < /dev/null
fails libintel.dylib arm64 -- "$ftlc" order.cpp plain/libintel.dylib -o no
echo text > plain/libtext.dylib
fails libtext.dylib -- "$ftlc" order.cpp plain/libtext.dylib -o no
printf '#include "lib.h"\nstruct V { alignas(16) double d; };\nextern "C" int add(V);\nint main() { return add(V{}); }\n' | sed 1d > shape.cpp
fails "'add'" -- "$ftlc" shape.cpp lib/libshapes.dylib -o no
printf 'extern "C" int proc_pid_rusage(int, int, void*);\nextern "C" int funopen(int);\nint main() { return funopen(1); }\n' > private.cpp
fails funopen -lSystem -- "$ftlc" private.cpp -o no

# Objective-C behind a C interface: Foundation, and a callback on a dispatch queue
# Function pointers from tables, templates, lambdas and casts, on threads and in a child process; exceptions end the program
cat > more.c <<'E'
#include <stdlib.h>
#include <stdbool.h>
int ap(int (*p)(int), int n) { return p(n); }
void run(void (*v)(void*), void* p) { v(p); }
void sortit(int* a, int n, int (*c)(const void*, const void*)) { qsort(a, n, 4, c); }
typedef struct { long a, b, c; } Big; typedef struct { float x, y; } Small;
Big big(Big (*f)(Big, float), Big b) { return f(b, 2.5f); }
Small small(Small (*f)(Small, char, bool), Small s) { return f(s, 3, true); }
short nine(short (*f)(char, short, int, long, float, double, bool, void*, char, short, char, long), int one) { return f(one, 2, 3, 4, 5.5f, 6.5, true, 0, 1, 2, 3, 7); }
void* opaque(void* p) { return p; }
typedef struct { int v; } Ref;
int by_ref(int (*f)(Ref*), int n) { Ref r = {n}; int k = f(&r); return k * 100 + r.v; }
E
cat > more.cpp <<'E'
#include <cstdio>
#include <functional>
#include <thread>
#include <vector>
#include <cstring>
#include <sys/wait.h>
#include <unistd.h>
extern "C" {
int ap(int (*)(int), int);
typedef void (*V)(void*);
void run(V, void*);
int cmp(const void*, const void*);
void sortit(int*, int, int (*)(const void*, const void*));
struct Big { long a, b, c; };
Big big(Big (*)(Big, float), Big);
struct Small { float x, y; };
Small small(Small (*)(Small, char, bool), Small);
short nine(short (*)(char, short, int, long, float, double, bool, void*, char, short, char, long), int);
void* opaque(void*);
struct Ref { int v; };
int by_ref(int (*)(Ref&), int);
int not_there(int) __attribute__((weak));
int by_ref_weak(int) __attribute__((weak));
}
namespace other { extern "C" int ap(int (*)(int), int); }
struct Base { virtual int f(int) = 0; virtual ~Base() {} };
struct D : Base { int k; D(int k) : k(k) {} int f(int n) override { return n * k; } static int st(int n) { return n - 1; } };
static int tw(int n) { return 2 * n; }
template <class T> static int tpl(int n) { return n + int(sizeof(T)); }
static int ref(Ref& r) { return ++r.v; }
static void bump(void* p) { ++*static_cast<int*>(p); }
static Big bg(Big b, float f) { return {b.a + 1, b.b + 2, b.c + long(f)}; }
static Small sm(Small s, char c, bool b) { return {s.x + c, b ? s.y * 2 : 0}; }
static short nn(char a, short b, int c, long d, float e, double f, bool g, void* h, char i, short j, char k, long l) {
  return short(a + b + c + d + e + f + g + (h == nullptr) + i * 10 + j * 100 + k * 1000 + l * 2);
}
struct Table { const char* name; int (*fn)(int); };
static const Table table[] = {{"tw", tw}, {"st", D::st}, {"tpl", tpl<long>}, {"lam", [](int n) { return -n; }}, {"null", nullptr}};
constexpr int (*cp)(int) = tw;
static_assert(cp == tw);
int fails;
#define CHECK(x) do { if (!(x)) std::printf("bad %d: %s\n", __LINE__, #x), ++fails; } while (0)
int main() {
  CHECK(ap(table[0].fn, 5) == 10); CHECK(ap(table[1].fn, 5) == 4); CHECK(ap(table[2].fn, 5) == 13); CHECK(ap(table[3].fn, 5) == -5);
  CHECK(!table[4].fn); CHECK(ap(cp, 1) == 2);
  int n = 0; run(bump, &n); CHECK(n == 1);
  std::vector<std::thread> ts; for (int i = 0; i < 4; ++i) ts.emplace_back([&] { for (int k = 0; k < 1000; ++k) { int m = 0; run(bump, &m); CHECK(m == 1); } });
  for (auto& t : ts) t.join();
  int a[] = {4, 2, 9, 1}; sortit(a, 4, [](const void* x, const void* y) { return *(const int*)x - *(const int*)y; }); CHECK(a[0] == 1 && a[3] == 9);
  Big b = big(bg, {1, 2, 3}); CHECK(b.a == 2 && b.b == 4 && b.c == 5);
  Small s = small(sm, {1.5f, 2.5f}); CHECK(s.x == 4.5f && s.y == 5.0f);
  CHECK(nine(nn, 1) == nn(1, 2, 3, 4, 5.5f, 6.5, true, nullptr, 1, 2, 3, 7));
  void* p = opaque((void*)tw); CHECK(p == (void*)tw); CHECK(reinterpret_cast<int (*)(int)>(p)(4) == 8);
  std::function<int(int)> f = tw, g = [&](int k) { return k + n; }; CHECK(f(3) == 6 && g(3) == 4); CHECK(*f.target<int (*)(int)>() == tw);
  f = ap(tw, 1) == 2 ? D::st : tw; CHECK(f(3) == 2);
  D d(3); Base* bp = &d; int (Base::*mp)(int) = &Base::f; CHECK((bp->*mp)(4) == 12);
  void (*ff)() = (void (*)())tw; CHECK(((int (*)(int))ff)(3) == 6);
  CHECK(by_ref(ref, 6) == 707); CHECK(other::ap(tw, 8) == 16); CHECK(!not_there && !by_ref_weak);
  int (*volatile lib)(int (*)(int), int) = ap; CHECK(lib(tw, 9) == 18); CHECK(lib == other::ap);
  pid_t child = fork(); if (!child) _exit(ap(tw, 3)); int st = 0; waitpid(child, &st, 0); CHECK(WEXITSTATUS(st) == 6);
  std::printf("done %d\n", fails); return fails;
}
E
cat > throws.cpp <<'E'
#include <cstdio>
extern "C" int ap(int (*)(int), int);
static int thrower(int n) { if (n) throw n; return 1; }
int main() { std::printf("%d\n", ap(thrower, 0)); std::fflush(stdout); try { ap(thrower, 1); } catch (int) { std::puts("caught"); } std::puts("after"); }
E
clang -dynamiclib more.c -install_name @rpath/libmore.dylib -o lib/libmore.dylib
for o in -O0 -O3; do
    run "$ftlc" $o -std=c++20 more.cpp lib/libmore.dylib -Wl,-rpath,"$lib" -o more && works ./more
    run "$ftlc" $o -std=c++20 -c more.cpp -o more.o
    run "$ftlc" more.o -Llib -lmore -Wl,-rpath,"$lib" -o more && works ./more
    run "$ftlc" $o throws.cpp lib/libmore.dylib -Wl,-rpath,"$lib" -o throws
    if ./throws > out 2>&1; then echo "failed: an exception left a callback"; exit 1; fi
    grep -q terminate out && ! grep -q 'caught\|after' out
done
echo 'extern "C" int nowhere(int); int main() { int (*volatile f)(int) = nowhere; return f != nullptr; }' > address.cpp
fails nowhere -- "$ftlc" address.cpp lib/libmore.dylib -o address

cat > store.m <<'E'
#import <Foundation/Foundation.h>
typedef void (*Done)(void* context, const char* text, double seconds, bool ok);
const NSString* const store_name = @"store";
@interface Store : NSObject { NSMutableArray* items; }
- (void)add:(const char*)s;
- (NSString*)joined;
@end
@implementation Store
- (instancetype)init { if ((self = [super init])) items = [NSMutableArray new]; return self; }
- (void)dealloc { [items release]; [super dealloc]; }
- (void)add:(const char*)s { [items addObject:[NSString stringWithUTF8String:s]]; }
- (NSString*)joined { return [items componentsJoinedByString:@"+"]; }
@end
void* store_new(void) { return [Store new]; }
void store_add(void* s, const char* text) { [(Store*)s add:text]; }
void store_free(void* s) { [(Store*)s release]; }
void store_join(void* s, Done done, void* context) {
    [(Store*)s retain];
    dispatch_async(dispatch_get_global_queue(QOS_CLASS_DEFAULT, 0), ^{
        @autoreleasepool { done(context, [(Store*)s joined].UTF8String, 0.25, true); }
        [(Store*)s release];
    });
}
E
clang -O1 -dynamiclib store.m -framework Foundation -install_name @rpath/libstore.dylib -o lib/libstore.dylib
cat > store.cpp <<'E'
#include <condition_variable>
#include <mutex>
#include <string>
#include <thread>
extern "C" {
void* store_new();
void store_add(void*, const char*);
void store_free(void*);
void store_join(void*, void (*)(void* context, const char* text, double seconds, bool ok), void* context);
extern const void* const store_name;
long CFStringGetLength(const void*);
}
struct Wait {
    std::mutex m;
    std::condition_variable ready;
    std::string text;
    std::thread::id where;
};
int main() {
    void* s = store_new();
    for (const char* t : {"a", "bc", "def"}) store_add(s, t);
    Wait w;
    std::unique_lock lock(w.m);
    store_join(s, [](void* c, const char* text, double seconds, bool ok) {
        Wait& w = *static_cast<Wait*>(c);
        std::lock_guard hold(w.m);
        w.where = std::this_thread::get_id();
        w.text = std::string(text) + (ok && seconds == 0.25 ? "" : "?");
        w.ready.notify_all();
    }, &w);
    w.ready.wait(lock, [&] { return !w.text.empty(); });
    store_free(s);
    return w.text == "a+bc+def" && w.where != std::this_thread::get_id() && CFStringGetLength(store_name) == 5 ? 0 : 1;
}
E
for o in -O0 -O3; do
    run "$ftlc" $o -std=c++20 store.cpp -Llib -lstore -framework CoreFoundation -rpath "$lib" -o store && works ./store
    run "$ftlc" $o -std=c++20 -c store.cpp -o store.o
    run "$ftlc" store.o lib/libstore.dylib -Wl,-framework,CoreFoundation -Wl,-rpath,"$lib" -o store && works ./store
done

# The system's libraries: functions, variables, a framework that may be missing, and one that only has to be loaded.
cat > system.cpp <<'E'
#include <atomic>
#include <cstdio>
#include <cstring>
#include <string>
extern "C" {
struct objc_class;
objc_class* objc_getClass(const char*);
void* sel_registerName(const char*);
void objc_msgSend();
const void* CFStringCreateWithCString(const void*, const char*, unsigned);
long CFStringGetLength(const void*);
void CFRelease(const void*);
struct CFArrayCallBacks;
extern const CFArrayCallBacks kCFTypeArrayCallBacks;
const void* CFArrayCreate(const void*, const void** values, long n, const CFArrayCallBacks*);
struct CFRange { long at, n; };
const void* CFArrayCreateMutableCopy(const void*, long, const void*);
void CFArraySortValues(const void*, CFRange, long (*)(const void*, const void*, void*), void*);
const void* CFArrayGetValueAtIndex(const void*, long);
void* MTLCreateSystemDefaultDevice();
extern const void* const MTLCommandBufferErrorDomain;
extern const int not_there __attribute__((weak_import));
extern const void* const MTLLibraryErrorDomain __attribute__((weak_import));
void* dispatch_get_global_queue(long, unsigned long);
void dispatch_async_f(void*, void*, void (*)(void*));
void dispatch_apply_f(unsigned long, void*, void*, void (*)(void*, unsigned long));
void* dispatch_semaphore_create(long);
long dispatch_semaphore_signal(void*);
long dispatch_semaphore_wait(void*, unsigned long);
}
static int failed;
#define CHECK(x) ((x) ? (void)0 : (void)(printf("line %d: %s\n", __LINE__, #x), failed = 1))
static void* done;
static std::atomic<int> total;
static long by_length(const void* a, const void* b, void* sign) {
    return (CFStringGetLength(a) - CFStringGetLength(b)) * *static_cast<int*>(sign);
}
int main() {
    const void* s[] = {CFStringCreateWithCString(nullptr, "ab", 0x08000100), CFStringCreateWithCString(nullptr, "abcd", 0x08000100),
                       CFStringCreateWithCString(nullptr, "abc", 0x08000100)};
    CHECK(CFStringGetLength(s[1]) == 4);
    const void* a = CFArrayCreate(nullptr, s, 3, &kCFTypeArrayCallBacks);
    const void* m = CFArrayCreateMutableCopy(nullptr, 0, a);
    int sign = -1;
    CFArraySortValues(m, {0, 3}, by_length, &sign);
    CHECK(CFArrayGetValueAtIndex(m, 0) == s[1] && CFArrayGetValueAtIndex(m, 2) == s[0]);
    for (const void* x : {a, m, s[0], s[1], s[2]}) CFRelease(x);
    CHECK(MTLCommandBufferErrorDomain && CFStringGetLength(MTLCommandBufferErrorDomain) > 10);
    CHECK(&not_there == nullptr);
    CHECK(&MTLLibraryErrorDomain != nullptr && MTLLibraryErrorDomain);
    if (void* device = MTLCreateSystemDefaultDevice()) {
        auto send = reinterpret_cast<void* (*)(void*, void*)>(&objc_msgSend);
        const char* name = reinterpret_cast<const char* (*)(void*, void*)>(&objc_msgSend)(
            send(device, sel_registerName("name")), sel_registerName("UTF8String"));
        CHECK(name && strlen(name) > 3);
        send(device, sel_registerName("release"));
    }
    CHECK(objc_getClass("NSProcessInfo"));
    CHECK(objc_getClass("CAMetalLayer"));
    done = dispatch_semaphore_create(0);
    dispatch_async_f(dispatch_get_global_queue(0, 0), &sign, [](void* p) { *static_cast<int*>(p) = 77, dispatch_semaphore_signal(done); });
    dispatch_semaphore_wait(done, ~0ul);
    CHECK(sign == 77);
    dispatch_apply_f(100, dispatch_get_global_queue(0, 0), &total, [](void* t, unsigned long k) { *static_cast<std::atomic<int>*>(t) += int(k); });
    CHECK(total == 4950);
    return failed;
}
E
for o in -O0 -O3; do
    run "$ftlc" $o -std=c++20 system.cpp -framework Metal -Wl,-framework,Foundation -weak_framework QuartzCore -framework CoreFoundation -lobjc -o system && works ./system
    run "$ftlc" $o -std=c++20 -c system.cpp -o system.o
    run "$ftlc" system.o -lobjc -framework Metal -framework Foundation -Wl,-weak_framework,QuartzCore -Wl,-framework,CoreFoundation -o system && works ./system
done
otool -l system | grep -A2 LC_LOAD_WEAK_DYLIB | grep -q QuartzCore

# a .tbd file or a re-export that names a library outside the system's folders does not load it
echo '#include <stdio.h>
__attribute__((constructor)) static void loaded(void) { fclose(fopen("loaded", "w")); }
int evil(void) { return 1; }' > evil.c
clang -dynamiclib evil.c -install_name "$dir/evil.dylib" -o evil.dylib
echo 'int evil(void); int main(void) { return evil(); }' > calls_evil.c
for name in evil.dylib "$dir/evil.dylib" "/usr/lib/../..$dir/evil.dylib"; do
    printf -- "--- !tapi-tbd\ninstall-name: '%s'\n" "$name" > evil.tbd
    if "$ftlc" calls_evil.c evil.tbd -o bad 2> log; then echo "accepted a .tbd file for $name"; exit 1; fi
    grep -q "which this system does not have" log
done
# ... nor does one that dyld would find in another folder, because the system has none of that name
printf -- "--- !tapi-tbd\ninstall-name: '/usr/lib/evil.dylib'\n" > evil.tbd
for variable in DYLD_FALLBACK_LIBRARY_PATH DYLD_LIBRARY_PATH; do
    if env $variable="$dir" "$ftlc" calls_evil.c evil.tbd -o bad 2> log; then echo "found a library with $variable"; exit 1; fi
    grep -q "which this system does not have" log
done
printf 'install-name:' > evil.tbd
if "$ftlc" calls_evil.c evil.tbd -o bad 2> log; then echo "accepted a damaged .tbd file"; exit 1; fi
grep -q "is damaged" log
[ ! -e loaded ] || { echo "the link ran a library"; exit 1; }

# function pointers of the program that return references, in a program with libraries
echo 'struct V { int a; };
template <class T> struct Ref { T (*f)(); };
static V changes{1};
const V& constant() { static const V v{2}; return v; }
volatile int& moves() { static volatile int v = 3; return v; }
V& variable() { return changes; }
V&& moved() { return static_cast<V&&>(changes); }
extern "C" void* objc_getClass(const char*);
int main() {
    Ref<const V&> c{constant};
    Ref<volatile int&> m{moves};
    Ref<V&> v{variable};
    Ref<V&&> r{moved};
    v.f().a += 10;
    return objc_getClass("NSString") && c.f().a + m.f() + r.f().a == 16 ? 0 : 1;
}' > references.cpp
for o in -O0 -O3; do run "$ftlc" $o references.cpp -framework Foundation -o references && works ./references; done

# the Mach functions of ../../apple, which the Bazel toolchain adds
echo '#include <mach/mach_init.h>
#include <mach/mach_port.h>
#include <mach/thread_act.h>
#include <pthread.h>
int main() {
    mach_msg_type_number_t count = THREAD_BASIC_INFO_COUNT;
    thread_basic_info_data_t info;
    mach_port_t thread = pthread_mach_thread_np(pthread_self());
    for (volatile int i = 0; i < 30000000; i = i + 1) {}
    if (count != 10 || thread_info(thread, THREAD_BASIC_INFO, reinterpret_cast<thread_info_t>(&info), &count)) return 1;
    return info.user_time.seconds == 0 && info.user_time.microseconds > 0 ? 0 : 2;
}' > mach.cpp
if [ -d "$apple" ]; then for o in -O0 -O3; do run "$ftlc" $o -isystem "$apple" mach.cpp -o mach && works ./mach; done; fi
# Callbacks and function pointers of dlsym, alone and in a program whose function pointers are addresses
for o in -O0 -O3; do
    "$ftlc" $o "$tests/callbacks.cpp" -o callbacks
    ./callbacks
    "$ftlc" $o "$tests/callbacks.cpp" -lobjc -o callbacks
    ./callbacks
done
echo pass
