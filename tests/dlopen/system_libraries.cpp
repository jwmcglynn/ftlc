// Loads glibc's libraries and calls them: argument and result types, errors, and threads on both sides.
#include <dlfcn.h>
#include <math.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>

template <class F> F* sym(void* lib, const char* name) { return reinterpret_cast<F*>(dlsym(lib, name)); }

static thread_local int own = 7;
static void* (*foreign_malloc)(size_t);
static void (*foreign_free)(void*);

static void* worker(void* arg) {
    for (int k = 0; k < 200; ++k) {
        char* p = static_cast<char*>(foreign_malloc(1000 + k));
        memset(p, k, 1000 + k);
        own += p[999] == char(k);
        foreign_free(p);
    }
    return reinterpret_cast<void*>(long(own) + long(arg));
}

int main() {
    void* m = dlopen("libm.so.6", RTLD_NOW | RTLD_LOCAL);
    if (!m) return fprintf(stderr, "%s\n", dlerror()), 1;
    if (fabs(sym<double(double)>(m, "cos")(1.0) - cos(1.0)) > 1e-15) return 2;
    if (sym<float(float, float, float)>(m, "fmaf")(2, 3, 4) != 10.0f) return 3;
    if (sym<double(double, int)>(m, "ldexp")(1.5, 4) != 24.0) return 4;
    dlerror();
    if (dlsym(m, "no_such_name") || !dlerror() || dlerror()) return 5;
    if (dlopen("libno_such.so", RTLD_NOW) || !dlerror()) return 6;

    if (sym<unsigned short(unsigned short)>(nullptr, "htons")(0xff01) != 0x01ff) return 7;
    if (sym<int(const char*)>(nullptr, "atoi")("-12") != -12) return 8;
    if (strcmp(sym<char*(const char*)>(nullptr, "getenv")("PATH"), getenv("PATH"))) return 9;

    auto* map = sym<char*(void*, size_t, int, int, int, long)>(nullptr, "mmap");
    char* page = map(nullptr, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (page == MAP_FAILED || page[4095]) return 13;
    page[0] = 1;
    if (map(nullptr, 4096, PROT_READ, MAP_PRIVATE, -1, 0) != MAP_FAILED) return 14;

    foreign_malloc = sym<void*(size_t)>(nullptr, "malloc");
    foreign_free = sym<void(void*)>(nullptr, "free");
    pthread_t t[16];
    for (long k = 0; k < 16; ++k)
        if (pthread_create(&t[k], nullptr, worker, reinterpret_cast<void*>(k))) return 10;
    for (long k = 0; k < 16; ++k) {
        void* r;
        if (pthread_join(t[k], &r) || long(r) != 207 + k) return 11;
    }
    return own == 7 && !dlclose(m) ? 0 : 12;
}
