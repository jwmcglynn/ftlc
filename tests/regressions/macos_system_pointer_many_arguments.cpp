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
template <class F> F find(const char* name) { return reinterpret_cast<F>(system_dlsym((void*)-2, name)); }
int main() {
    if (find<long (*)(long, long, long, long, long, bool)>("ftl_test_six")(1, 2, 3, 4, 5, true) != 154321) return 1;
    if (find<long (*)(long, long, long, long, long, long, long, long, long, long)>("ftl_test_ten")(1, 2, 3, 4, 5, 6, 7, 8, 9, 10) != 385) return 2;
    if (find<double (*)(void*, long, double, double, double, double, long, long, long, int)>("ftl_test_mixed")(&calls, 2, 1, 2, 3, 4, 3, 4, 5, 6) != 43231) return 3;
    if (find<long (*)(long, int)>("ftl_test_int")(1, -2) != -199999) return 5;
    return calls == 3 ? 0 : 4;
}
#endif
