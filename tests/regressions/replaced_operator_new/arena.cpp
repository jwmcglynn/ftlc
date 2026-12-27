// Replaces operator new for the whole program with memory that malloc knows nothing about.
#include <cstddef>
#include <cstdlib>
#include <new>

long g_live = 0, g_total = 0, g_foreign = 0;
long g_wide_new = 0, g_wide_delete = 0, g_null = 0;
alignas(64) static unsigned char g_arena[8 << 20];
static std::size_t g_used = 0;

static void* Take(std::size_t n, std::size_t align) {
  g_used = (g_used + align - 1) & ~(align - 1);
  if (g_used + n > sizeof g_arena) std::abort();
  void* p = g_arena + g_used;
  g_used += n ? n : 1;
  ++g_live, ++g_total;
  for (std::size_t i = 0; i < n; ++i) static_cast<unsigned char*>(p)[i] = 0xa5;
  return p;
}
static void Give(void* p) {
  if (!p) { ++g_null; return; }
  auto* c = static_cast<unsigned char*>(p);
  if (c < g_arena || c >= g_arena + sizeof g_arena) ++g_foreign;
  --g_live;
}
void* operator new(std::size_t n) { return Take(n, 16); }
void* operator new[](std::size_t n) { return Take(n, 16); }
void* operator new(std::size_t n, std::align_val_t a) { ++g_wide_new; return Take(n, std::size_t(a)); }
void operator delete(void* p) noexcept { Give(p); }
void operator delete[](void* p) noexcept { Give(p); }
void operator delete(void* p, std::size_t) noexcept { Give(p); }
void operator delete(void* p, std::align_val_t) noexcept { ++g_wide_delete; Give(p); }
void operator delete(void* p, std::size_t, std::align_val_t) noexcept { ++g_wide_delete; Give(p); }
