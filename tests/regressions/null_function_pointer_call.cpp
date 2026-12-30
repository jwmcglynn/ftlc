// A call through a null function pointer must fault at address 0. It returned without an error.
// On Linux the program counter must be 0 too, as with other compilers.
#include <csetjmp>
#include <csignal>
#include <cstdio>
#include <functional>
#include <string>
#if defined(__linux__)
#include <ucontext.h>
#endif

static sigjmp_buf env;
static void* volatile fault = &env;
static volatile unsigned long pc = 0;
static void on_fault(int, siginfo_t* info, void* context) {
    fault = info->si_addr;
#if defined(__linux__) && defined(__x86_64__)
    pc = static_cast<ucontext_t*>(context)->uc_mcontext.gregs[REG_RIP];
#elif defined(__linux__) && defined(__aarch64__)
    pc = static_cast<ucontext_t*>(context)->uc_mcontext.pc;
#endif
    siglongjmp(env, 1);
}
template <class F> static bool faults(F f) {
    fault = &env;
    if (sigsetjmp(env, 1)) return fault == nullptr && pc == 0;
    f();
    return false;
}

static int calls = 0;
static void one() { ++calls; }
static void two() { calls += 2; }
static void three() { calls += 3; }
static void four() { calls += 4; }
static void five() { calls += 5; }
static void six() { calls += 6; }
static int add(int a, int b) { return a + b; }
static std::string name(const std::string& s, double) { return s + "!"; }

using Plain = void (*)();
using Add = int (*)(int, int);
using Name = std::string (*)(const std::string&, double);
volatile Plain plain = nullptr;
volatile Add adder = nullptr;
volatile Name namer = nullptr;
volatile Plain all[] = {one, two, three, four, five, six};

int main() {
    struct sigaction sa {};
    sa.sa_sigaction = on_fault;
    sa.sa_flags = SA_SIGINFO;
    sigaction(SIGSEGV, &sa, nullptr);
    sigaction(SIGBUS, &sa, nullptr);
    if (!faults([] { plain(); })) return 1;
    if (!faults([] { calls += adder(1, 2); })) return 2;
    if (!faults([] { calls += int(namer("a", 1).size()); })) return 3;
    if (calls != 0) return 4;
    for (auto& f : all) f();
    adder = add, namer = name, plain = one;
    plain();
    if (calls != 22 || adder(1, 2) != 3 || namer("a", 1) != "a!") return 5;
    std::function<void()> empty;
    try {
        empty();
        return 6;
    } catch (const std::bad_function_call&) {
    }
    return 0;
}
