// Blocks from alloca are separate, aligned and live until the function returns. They are on the stack, so each level of
// a recursion uses it, and they leave the locals, the stack arguments and the saved registers alone.
#include <csetjmp>
#include <cstdint>
#include <cstring>
#include <vector>

#if defined(__wasm__) || defined(_WIN32)
constexpr bool on_stack = false;
#else
constexpr bool on_stack = true;
#endif

[[gnu::noinline]] void descend(std::size_t step, std::vector<std::uintptr_t>& frames, int depth) {
    auto* block = static_cast<volatile char*>(__builtin_alloca(step));
    block[0] = 1;
    block[step - 1] = 1;
    frames.push_back(reinterpret_cast<std::uintptr_t>(__builtin_frame_address(0)));
    if (depth < 8) descend(step, frames, depth + 1);
    block[0] = 0;
}

[[gnu::noinline]] int in_loop(int n, std::size_t size) {
    char* blocks[16];
    for (int i = 0; i < n; ++i) {
        blocks[i] = static_cast<char*>(__builtin_alloca(size));
        std::memset(blocks[i], i + 1, size);
    }
    int bad = 0;
    for (int i = 0; i < n; ++i)
        for (std::size_t k = 0; k < size; ++k) bad += blocks[i][k] != i + 1;
    return bad;
}

[[gnu::noinline]] long many(long a, long b, long c, long d, long e, long f, long g, long h, long i, long j, long k,
                            const char* block) {
    return a + 2 * b + 3 * c + 4 * d + 5 * e + 6 * f + 7 * g + 8 * h + 9 * i + 10 * j + 11 * k + block[0];
}

// many values live across the blocks and calls, some of them in stack slots, and calls with stack arguments
[[gnu::noinline]] long pressure(long s, std::size_t n) {
    long v[24];
    for (int i = 0; i < 24; ++i) v[i] = s * (i + 1);
    long a = s + 1, b = s + 2, c = s + 3, d = s + 4, e = s + 5, f = s + 6, g = s + 7, h = s + 8, i = s + 9, j = s + 10,
         k = s + 11;
    long sum = 0;
    for (int r = 0; r < 3; ++r) {
        auto* p = static_cast<char*>(__builtin_alloca(n));
        std::memset(p, r, n);
        sum += many(a, b, c, d, e, f, g, h, i, j, k, p);
        auto* q = static_cast<char*>(__builtin_alloca(n + 5));
        std::memset(q, 9, n + 5);
        sum += many(k, j, i, h, g, f, e, d, c, b, a, p);
        if (p[n - 1] != r) return -1;
    }
    for (int x = 0; x < 24; ++x) sum += v[x] - s * (x + 1);
    return sum + (a + b + c + d + e + f + g + h + i + j + k) - (11 * s + 66);
}

[[gnu::noinline]] bool over_aligned(std::size_t n) {
    alignas(64) char local[64];
    std::memset(local, 7, sizeof local);
    auto* p = static_cast<char*>(__builtin_alloca_with_align(n, 1024));
    std::memset(p, 1, n);
    bool ok = reinterpret_cast<std::uintptr_t>(p) % 128 == 0 && reinterpret_cast<std::uintptr_t>(local) % 64 == 0;
    for (char x : local) ok = ok && x == 7;
    return ok;
}

[[gnu::noinline]] int last_byte(const char* p, std::size_t n) { return p[n - 1]; }
// the call must not reuse the frame that holds the block
[[gnu::noinline]] int not_a_tail_call(std::size_t n) {
    auto* p = static_cast<char*>(__builtin_alloca(n));
    std::memset(p, 5, n);
    return last_byte(p, n);
}

struct Watch {
    int& count;
    ~Watch() { ++count; }
};
[[gnu::noinline]] int throws(std::size_t n, int& count) {
    Watch w{count};
    auto* p = static_cast<char*>(__builtin_alloca(n));
    std::memset(p, 3, n);
    if (p[n / 2] == 3) throw int(p[n - 1]);
    return 0;
}

std::jmp_buf env;
[[gnu::noinline]] void jump(std::size_t n) {
    auto* p = static_cast<volatile char*>(__builtin_alloca(n));
    p[0] = 1;
    std::longjmp(env, p[0]);
}
[[gnu::noinline]] int jumps(std::size_t n) {
    auto* p = static_cast<char*>(__builtin_alloca(n));
    std::memset(p, 6, n);
    volatile int rounds = 0;
    if (setjmp(env) != 0 && rounds == 100) return p[n - 1];
    rounds = rounds + 1;
    jump(100000);
    return 0;
}

int main(int argc, char**) {
    std::size_t one = std::size_t(argc);
    for (std::size_t step : {4096 * one, 100000 * one}) {
        std::vector<std::uintptr_t> frames;
        descend(step, frames, 0);
        if (frames.size() != 9) return 1;
        for (std::size_t i = 1; on_stack && i < frames.size(); ++i) {
            std::uintptr_t used = frames[i - 1] - frames[i];
            if (used < step || used > step + 1024) return 2;
        }
    }
    for (std::size_t size : {one, 32 * one, 4095 * one, 4096 * one, 4097 * one, 20000 * one})
        if (in_loop(16, size)) return 3;
    if (pressure(long(one), 40 * one) != 3 * (many(2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, "") +
                                               many(12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, "")) + 2 * 3) return 4;
    if (!over_aligned(100 * one) || !over_aligned(9000 * one)) return 5;
    if (not_a_tail_call(5000 * one) != 5) return 6;
    int count = 0;
    for (int i = 0; i < 1000; ++i)
        try {
            throws(50000 * one, count);
            return 7;
        } catch (int x) {
            if (x != 3) return 8;
        }
    if (count != 1000) return 9;
    if (jumps(3000 * one) != 6) return 10;
    return 0;
}
