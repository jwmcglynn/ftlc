// Only the plain forms are replaced, by a pool with a header in front of each block. A block from anywhere else must not
// reach this operator delete, and over-aligned types keep the default functions.
#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <list>
#include <map>
#include <memory>
#include <new>
#include <sstream>
#include <string>
#include <vector>

struct Header {
  std::size_t units;
  std::size_t mark;
};
static long g_live, g_total, g_foreign;
void* operator  new(std::size_t n) {
  auto* h = static_cast<Header*>(std::malloc(n + sizeof(Header)));
  if (!h) std::abort();
  h->units = n, h->mark = 0x600d;
  ++g_live, ++g_total;
  return h + 1;
}
void operator delete(void* p) noexcept {
  if (!p) return;
  auto* h = static_cast<Header*>(p) - 1;
  if (h->mark != 0x600d) {
    ++g_foreign;
    return;
  }
  h->mark = 0, --g_live;
  std::free(h);
}
void operator delete(void* p, std::size_t) noexcept { operator delete(p); }

struct Entry {  // 32 bytes, but not over-aligned
  std::string name;
  long id;
};
struct Flat {
  long v[4];
};
struct alignas(64) Wide {
  double v[8];
};
struct Tree {
  alignas(32) float m[8];
  std::vector<Tree> kids;
};
class Late;
struct Holder {
  std::vector<Late> v;
  Holder();
  ~Holder();
};
std::vector<Late> Make();
extern std::vector<Late> g_late;
class alignas(32) Late {
 public:
  float m[8];
};
Holder::Holder() : v(3) {}
Holder::~Holder() {}
std::vector<Late> Make() { return std::vector<Late>(2); }
std::vector<Late> g_late;
template <class T> std::size_t Count(const std::vector<T>& v) { return v.size(); }
template <class T> struct IsVector { static constexpr bool value = false; };
template <class T> struct IsVector<std::vector<T>> { static constexpr bool value = true; };
static_assert(IsVector<std::vector<Late>>::value);
struct Picky {  // may throw when moved, so growing copies
  alignas(64) int id;
  std::string name;
  Picky(int i) : id(i), name("a long string that is not stored inline") {}
  Picky(const Picky& o) : id(o.id), name(o.name) {}
};

static int g_bad = 0;
template <class F> void Check(const char* what, bool uses_new, F f) {
  long live = g_live, total = g_total, foreign = g_foreign;
  f();
  if (g_live != live || g_foreign != foreign || (g_total != total) != uses_new)
    std::printf("%s: live %ld foreign %ld total %ld\n", what, g_live - live, g_foreign - foreign, g_total - total), ++g_bad;
}
#define EXPECT(x) if (!(x)) std::printf("line %d: %s\n", __LINE__, #x), ++g_bad

int main() {
  Check("32-byte elements", true, [] {
    std::vector<Entry> v;
    long sum = 0;
    for (int i = 0; i < 40; ++i) v.push_back({"a long string that is not stored inline", i});
    for (auto& e : v) sum += e.id + long(e.name.size());
    EXPECT(sum == 780 + 40 * 39);
    std::vector<Flat> f;
    for (long i = 0; i < 100; ++i) f.push_back({{i, i, i, i}});
    std::vector<Flat> g = f;
    g.resize(300);
    EXPECT(g[99].v[3] == 99 && g[299].v[0] == 0);
    std::stable_partition(g.begin(), g.end(), [](const Flat& x) { return x.v[0] & 1; });
    std::inplace_merge(f.begin(), f.begin() + 50, f.end(), [](const Flat& a, const Flat& b) { return a.v[0] < b.v[0]; });
  });
  Check("over-aligned", false, [] {
    std::vector<Wide> v(3);
    for (int i = 0; i < 20; ++i) v.push_back(Wide{{double(i)}});
    v.insert(v.begin() + 1, v[5]);
    EXPECT(v.size() == 24 && v[1].v[0] == 2 && v[23].v[0] == 19);
    for (auto& w : v) EXPECT(reinterpret_cast<std::size_t>(&w) % 64 == 0);
    std::vector<Wide> w = v;
    v.clear();
    v = std::move(w);
    EXPECT(v.size() == 24);
    std::list<Wide> l(3);
    delete new Wide;
    auto p = std::make_unique<Wide>();
  });
  Check("over-aligned, named before it is complete", false, [] {
    Tree t{};
    t.kids.resize(3);
    t.kids[1].kids.push_back(Tree{});
    Tree u = t;
    u = t;
    EXPECT(u.kids.size() == 3 && Count(u.kids[1].kids) == 1);
    Holder h;
    std::vector<Late> w = h.v;
    h.v = w;
    w = Make();
    EXPECT(Count(h.v) == 3 && Count(w) == 2 && g_late.empty());
    for (int i = 0; i < 9; ++i) h.v.push_back(h.v[0]);
    for (auto& x : h.v) EXPECT(reinterpret_cast<std::size_t>(&x) % 32 == 0);
  });
  Check("over-aligned in vectors", true, [] {
    std::vector<std::vector<Wide>> v(2, std::vector<Wide>(3));
    std::vector<std::vector<Wide>> w = v;
    w.resize(1);
    w = v;
    v.push_back(v[0]);
    v[0].insert(v[0].begin(), 5, v[1][0]);
    EXPECT(v.size() == 3 && v[0].size() == 8 && w[1].size() == 3);
    for (auto& x : v)
      for (auto& y : x) EXPECT(reinterpret_cast<std::size_t>(&y) % 64 == 0);
  });
  Check("over-aligned, copied to grow", true, [] {
    std::vector<Picky> v;
    for (int i = 0; i < 20; ++i) v.emplace_back(i);
    v.insert(v.begin() + 2, v[9]);
    v.erase(v.begin());
    v.reserve(100);
    v.shrink_to_fit();
    EXPECT(v.size() == 20 && v[1].id == 9 && v[19].id == 19 && v[19].name.size() == 39);
    for (auto& x : v) EXPECT(reinterpret_cast<std::size_t>(&x) % 64 == 0);
  });
  Check("stream", true, [] {
    std::ostringstream o;
    for (int i = 0; i < 100; ++i) o << "abcdefgh";
    std::string s = std::move(o).str();
    EXPECT(s.size() == 800);
  });
  return g_bad;
}
