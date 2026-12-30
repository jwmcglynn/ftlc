// Callbacks, variadic calls and std::function with functions of a loaded library.
#include <dlfcn.h>
#include <functional>
#include <stdio.h>
#include <string.h>

static int up(const void* a, const void* b) { return *(const int*)a - *(const int*)b; }
static int down(const void* a, const void* b) { return *(const int*)b - *(const int*)a; }
static int own_format(char* to, size_t n, const char*, ...) { return snprintf(to, n, "own"); }
struct Table { int (*compare)(const void*, const void*); };

int main(int argc, char**) {
    using Compare = int (*)(const void*, const void*);
    auto sort = reinterpret_cast<void (*)(void*, size_t, size_t, Compare)>(dlsym(RTLD_DEFAULT, "qsort"));
    if (!sort) return 1;
    int v[] = {3, 1, 2};
    sort(v, 3, sizeof *v, up);
    if (v[0] != 1 || v[2] != 3) return 2;
    sort(v, 3, sizeof *v, argc > 5 ? up : down);
    if (v[0] != 3 || v[2] != 1) return 3;
    Table t{__builtin_ftl_callback(up)};
    auto untyped = reinterpret_cast<void (*)(void*, size_t, size_t, void*)>(dlsym(RTLD_DEFAULT, "qsort"));
    untyped(v, 3, sizeof *v, (void*)t.compare);
    if (v[0] != 1 || v[2] != 3) return 4;
    int (*format)(char*, size_t, const char*, ...) = reinterpret_cast<decltype(format)>(dlsym(RTLD_DEFAULT, "snprintf"));
    char text[64];
    format(text, sizeof text, "%d %s %.2f %ld", 7, "x", 1.5, 1L << 40);
    if (strcmp(text, "7 x 1.50 1099511627776")) return printf("%s\n", text), 5;
    if (argc < 5) format = own_format;
    format(text, sizeof text, "%d", 1);
    if (strcmp(text, "own")) return 6;
    std::function<int(int)> f = reinterpret_cast<int (*)(int)>(dlsym(RTLD_DEFAULT, "abs"));
    if (f(-7) != 7) return 7;
    f = [argc](int x) { return x + argc; };
    if (f(1) != argc + 1) return 8;
    return 0;
}
