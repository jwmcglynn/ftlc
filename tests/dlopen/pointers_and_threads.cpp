// What a program does with function pointers, std::function and thread ids must not change with -fdlopen.
#include <atomic>
#include <dlfcn.h>
#include <functional>
#include <pthread.h>
#include <signal.h>
#include <string.h>
#include <system_error>
#include <thread>
#include <time.h>
#include <unistd.h>

using Six = int(int, int, int, int, int, int);
template <int N> int six(int a, int b, int c, int d, int e, int f) {
    return N * 1000000 + a * 100000 + b * 10000 + c * 1000 + d * 100 + e * 10 + f;
}
static Six* table[] = {six<1>, six<2>, six<3>, six<4>, six<5>, six<6>, six<7>};
using Nine = long(long, long, long, long, long, long, long, long, long);
template <int N> long nine(long a, long, long, long, long, long, long, long, long i) { return N * 100 + a * 10 + i; }
static Nine* wide[] = {nine<1>, nine<2>, nine<3>, nine<4>, nine<5>, nine<6>};

static std::atomic<int> hits{0};
static void on_signal(int) { ++hits; }

int main(int argc, char**) {
    for (int k = 0; k < 7; ++k)
        if (table[(k + argc) % 7](1, 2, 3, 4, 5, 6) != ((k + argc) % 7 + 1) * 1000000 + 123456) return 1;
    for (int k = 0; k < 6; ++k)
        if (wide[(k + argc) % 6](4, 0, 0, 0, 0, 0, 0, 0, 7) != ((k + argc) % 6 + 1) * 100 + 47) return 2;

    void* m = dlopen("libm.so.6", RTLD_NOW);
    std::function<double(double)> f = reinterpret_cast<double (*)(double)>(dlsym(m, "floor"));
    if (f(2.5) != 2.0) return 3;
    void* c = dlopen("libc.so.6", RTLD_NOW);
    auto copy = reinterpret_cast<void* (*)(void*, const void*, size_t)>(dlsym(c, "memcpy"));
    char text[8] = {};
    if (copy(text, "loaded", 7) != text || strcmp(text, "loaded")) return 4;

    signal(SIGUSR1, on_signal);
    std::atomic<int> stage{0};
    std::atomic<bool> same{false}, named{false};
    std::thread::id inside;
    std::thread t([&] {
        inside = std::this_thread::get_id();
        char name[16] = {};
        named = !pthread_setname_np(pthread_self(), "worker") && !pthread_getname_np(pthread_self(), name, 16)
             && !strcmp(name, "worker");
        stage = 1;
        while (stage == 1) usleep(100);
        same = inside == std::this_thread::get_id();
    });
    while (stage == 0) usleep(100);
    if (t.get_id() != inside || inside == std::this_thread::get_id()) return 5;
    if (!named) return 6;
    clockid_t clock;
    if (pthread_getcpuclockid(t.native_handle(), &clock)) return 7;
    if (pthread_kill(t.native_handle(), SIGUSR1)) return 8;
    for (int k = 0; k < 20000 && !hits; ++k) usleep(100);
    if (hits != 1) return 9;
    stage = 2;
    t.join();
    if (!same) return 10;

    std::atomic<int> refused{0};
    std::thread self;
    std::atomic<bool> ready{false};
    self = std::thread([&] {
        while (!ready) usleep(100);
        try { self.join(); } catch (const std::system_error&) { refused = 1; }
    });
    ready = true;
    while (!refused) usleep(100);
    self.join();

    std::atomic<int> done{0};
    for (int k = 0; k < 50; ++k) std::thread([&] { ++done; }).detach();
    while (done != 50) usleep(100);
    return 0;
}
