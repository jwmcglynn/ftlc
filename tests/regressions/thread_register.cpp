// Reading the thread register with inline assembly, as allocators do to name a thread.
#include <pthread.h>
#include <stdint.h>
static uintptr_t self() {
    uintptr_t id = 0;
#if defined(__linux__) && defined(__aarch64__)
    __asm__ volatile("mrs %0, tpidr_el0" : "=r"(id));
#elif defined(__linux__) && defined(__x86_64__)
    __asm__("movq %%fs:0, %0" : "=r"(id) : :);
#else
    id = reinterpret_cast<uintptr_t>(pthread_self());
#endif
    return id;
}
static uintptr_t other;
static void* run(void*) {
    other = self();
    return other == self() ? nullptr : &other;
}
int main() {
    uintptr_t mine = self();
    pthread_t t;
    void* bad = nullptr;
    if (pthread_create(&t, nullptr, run, nullptr) || pthread_join(t, &bad) || bad) return 1;
    if (!mine || !other || mine == other || mine != self()) return 2;
#if defined(__linux__) && defined(__aarch64__)
    if (mine != reinterpret_cast<uintptr_t>(__builtin_thread_pointer())) return 3;
#endif
    return 0;
}
