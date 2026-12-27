// macOS: a call through the address of a system function skipped the call and returned 0 when it had more
// than five integer arguments. Metal's and AppKit's objc_msgSend calls often do.
#ifndef __APPLE__
int main() {}
#else
extern "C" __attribute__((import_module("/usr/lib/libSystem.B.dylib"), import_name("dlsym"))) void* system_dlsym(void*, const char*);
static int calls;
extern "C" __attribute__((used, export_name("ftl_test_six"))) long six(long a, long b, long c, long d, long e, bool f) {
    ++calls;
    return a + 10 * b + 100 * c + 1000 * d + 10000 * e + 100000 * f;
}
extern "C" __attribute__((used, export_name("ftl_test_ten"))) long ten(long a, long b, long c, long d, long e, long f, long g, long h, long i, long j) {
    ++calls;
    return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g + 8 * h + 9 * i + 10 * j;
}
extern "C" __attribute__((used, export_name("ftl_test_mixed"))) double mixed(void* a, long b, double r, double g, double bl, double al, long c, long d, long e, int f) {
    ++calls;
    return (a ? 1 : 0) + b + r * 10 + g * 100 + bl * 1000 + al * 10000 + c + d + e + f;
}
// at -O3 an exported function used an int or bool parameter before converting it
extern "C" __attribute__((used, export_name("ftl_test_int"))) long with_int(long a, int f) { return a + 100000 * f; }
// small arguments after the eighth share stack words: bool, int | short, signed char | long | bool
extern "C" __attribute__((used, export_name("ftl_test_small"))) long small(void* a, long b, long c, long d, long e, long f, long g, long h, long w0, long w1, long w2, long w3) {
    ++calls;
    return (a ? 1 : 0) + b + c + d + e + f + g + h + (w0 & 255) * 100 + int(w0 >> 32) * 1000l + short(w1) * 7 + (signed char)(w1 >> 16) * 3 + w2 * 11 + (w3 & 255) * 13;
}
// stack words: char16_t, enum | reference | bool; the floating-point arguments between them use registers
enum class Tone : unsigned char { Low = 3, High = 200 };
extern "C" __attribute__((used, export_name("ftl_test_kinds"))) double kinds(long a, long b, long c, long d, long e, long f, long g, long h, double x, double y, long w0, long* w1, long w2) {
    ++calls;
    return a + b + c + d + e + f + g + h + x * 2 + y * 4 + (w0 & 0xffff) + ((w0 >> 16) & 255) * 1000 + *w1 + (w2 & 255) * 7;
}
// what a library may do: only the low half of the register is the result
extern "C" __attribute__((used, export_name("ftl_test_low"))) long low(unsigned long v) { return ++calls, long(v); }
__attribute__((noinline)) unsigned tail(unsigned (*p)(unsigned long), unsigned long v) { return p(v); }
template <class F> F find(const char* name) { return reinterpret_cast<F>(system_dlsym((void*)-2, name)); }
int main() {
    if (find<long (*)(long, long, long, long, long, bool)>("ftl_test_six")(1, 2, 3, 4, 5, true) != 154321) return 1;
    if (find<long (*)(long, long, long, long, long, long, long, long, long, long)>("ftl_test_ten")(1, 2, 3, 4, 5, 6, 7, 8, 9, 10) != 385) return 2;
    if (find<double (*)(void*, long, double, double, double, double, long, long, long, int)>("ftl_test_mixed")(&calls, 2, 1, 2, 3, 4, 3, 4, 5, 6) != 43231) return 3;
    if (find<long (*)(long, int)>("ftl_test_int")(1, -2) != -199999) return 5;
    if (find<long (*)(void*, long, long, long, long, long, long, long, bool, int, short, signed char, long, bool)>("ftl_test_small")(&calls, 1, 1, 1, 1, 1, 1, 1, true, -5, -6, -7, 8, true) != 8 + 100 - 5000 - 42 - 21 + 88 + 13) return 6;
    long seen = 50;
    if (find<double (*)(long, long, long, long, long, long, long, long, char16_t, double, Tone, long&, double, bool)>("ftl_test_kinds")(1, 1, 1, 1, 1, 1, 1, 1, u'A', 0.5, Tone::High, seen, 0.25, true) != 8 + 1 + 1 + 65 + 200000 + 50 + 7) return 8;
    auto half = find<unsigned (*)(unsigned long)>("ftl_test_low");
    unsigned long r = half(0x100000005ul + (calls > 99)), t = tail(half, 0x100000006ul + (calls > 99));
    if (r != 5 || t != 6) return 7;
    return calls == 7 ? 0 : 4;
}
#endif
