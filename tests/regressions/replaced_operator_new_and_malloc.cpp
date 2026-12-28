// A program may replace malloc and free as well as operator new and operator delete. Containers use operator new, and
// what one pair hands out goes back to the same pair, also for over-aligned types.
#include <cstddef>
#include <cstdint>
#include <list>
#include <map>
#include <new>
#include <set>
#include <string>
#include <vector>

alignas(64) static unsigned char g_arena[1 << 26];
static std::size_t g_used;
static long g_news, g_deletes, g_bad;

// Each block starts 64 bytes after its header, which says who made it.
static void* Take(std::size_t n, std::size_t align, std::uint64_t owner) {
  if (align < 64) align = 64;
  std::size_t at = __atomic_fetch_add(&g_used, ((n + 63) & ~std::size_t(63)) + 64 + align, __ATOMIC_RELAXED);
  if (n > sizeof g_arena || at + n + 64 + align > sizeof g_arena) return nullptr;
  unsigned char* p = reinterpret_cast<unsigned char*>(
      (reinterpret_cast<std::uintptr_t>(g_arena + at) + 64 + align - 1) & ~std::uintptr_t(align - 1));
  reinterpret_cast<std::uint64_t*>(p)[-1] = owner;
  reinterpret_cast<std::size_t*>(p)[-2] = n;
  return p;
}
static void Give(void* p, std::uint64_t owner) {
  if (!p) return;
  std::uint64_t& tag = static_cast<std::uint64_t*>(p)[-1];
  if (tag != owner) ++g_bad;
  tag = 0;
}
extern "C" {
void* malloc(std::size_t n) { return Take(n, 16, 1); }
void free(void* p) { Give(p, 1); }
void* calloc(std::size_t n, std::size_t m) {
  void* p = Take(n * m, 16, 1);
  return p ? __builtin_memset(p, 0, n * m) : p;
}
void* realloc(void* p, std::size_t n) {
  void* q = Take(n, 16, 1);
  if (p && q) {
    std::size_t old = static_cast<std::size_t*>(p)[-2];
    __builtin_memcpy(q, p, old < n ? old : n);
    Give(p, 1);
  }
  return q;
}
}
void* operator new(std::size_t n) { ++g_news; return Take(n, 16, 2); }
void operator delete(void* p) noexcept { g_deletes += p != nullptr; Give(p, 2); }
void operator delete(void* p, std::size_t) noexcept { g_deletes += p != nullptr; Give(p, 2); }
void* operator new(std::size_t n, std::align_val_t a) { ++g_news; return Take(n, std::size_t(a), 3); }
void operator delete(void* p, std::align_val_t) noexcept { g_deletes += p != nullptr; Give(p, 3); }
void operator delete(void* p, std::size_t, std::align_val_t) noexcept { g_deletes += p != nullptr; Give(p, 3); }

struct alignas(32) Wide {
  float f[8];
};
template <class F> static bool Balanced(F f) {
  long news = g_news, live = g_news - g_deletes;
  f();
  return g_news > news && g_news - g_deletes == live && !g_bad;
}

int main() {
  bool ok = true;
  if (!Balanced([&] {
        std::vector<Wide> v;
        for (int i = 0; i < 100; ++i) v.push_back({{float(i)}});
        ok &= v[99].f[0] == 99 && reinterpret_cast<std::uintptr_t>(v.data()) % 32 == 0;
      })) return 1;
  if (!Balanced([&] {
        std::map<int, Wide> m;
        for (int i = 0; i < 50; ++i) m[i].f[1] = float(i);
        m.erase(3);
        ok &= m.size() == 49 && m[7].f[1] == 7;
      })) return 2;
  if (!Balanced([&] {
        std::map<int, int> m;
        std::set<std::string> s;
        std::list<int> l;
        for (int i = 0; i < 50; ++i) m[i] = i, s.insert("a name that is too long to be stored inline " + std::to_string(i)), l.push_back(i);
        ok &= m.size() == 50 && s.size() == 50 && l.back() == 49;
      })) return 3;
  if (!Balanced([&] {
        std::string s;
        for (int i = 0; i < 2000; ++i) s += "ab";
        std::vector<int> v(3000);
        v.resize(9000, 5);
        ok &= s.size() == 4000 && v[0] == 0 && v[8999] == 5;
      })) return 4;
  void* p = malloc(10);
  p = realloc(p, 5000);
  free(p);
  return ok && !g_bad ? 0 : 5;
}
