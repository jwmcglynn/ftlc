// Every container and smart pointer must take its memory from the replacement, also in a file that does not define it.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <list>
#include <map>
#include <memory>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

extern long g_live, g_total, g_foreign, g_wide_new, g_wide_delete, g_null;
int Early();
static int g_bad = 0;

struct Node {
  std::string name;
  std::unique_ptr<Node> next;
};
struct alignas(64) Wide {
  double v[8];
};
template <class F> void Check(const char* what, F f) {
  long live = g_live, total = g_total, foreign = g_foreign;
  f();
  if (g_total == total) std::printf("%s: no allocation seen\n", what), ++g_bad;
  if (g_live != live) std::printf("%s: %ld live\n", what, g_live - live), ++g_bad;
  if (g_foreign != foreign) std::printf("%s: %ld foreign\n", what, g_foreign - foreign), ++g_bad;
}
#define EXPECT(x) if (!(x)) std::printf("line %d: %s\n", __LINE__, #x), ++g_bad

int main() {
  if (Early()) std::printf("early: allocations missed\n"), ++g_bad;
  Check("vector", [] {
    std::vector<int> v;
    for (int i = 0; i < 5000; ++i) v.push_back(i);
    long sum = 0;
    for (int x : v) sum += x;
    EXPECT(sum == 12497500);
    v.shrink_to_fit();
    std::vector<int> zero(300);
    for (int x : zero) EXPECT(x == 0);
    zero.resize(4000);
    for (int x : zero) EXPECT(x == 0);
    zero.assign(9000, 7);
    EXPECT(zero[8999] == 7);
  });
  Check("vector of strings", [] {
    std::vector<std::string> v;
    for (int i = 0; i < 200; ++i) v.push_back("a string that is too long to be stored inline " + std::to_string(i));
    v.push_back(v[0]);
    v.insert(v.begin() + 3, v[7]);
    std::vector<std::string> copy = v;
    EXPECT(copy[3] == "a string that is too long to be stored inline 7" && copy.back() == copy[0]);
  });
  Check("string", [] {
    std::string s;
    for (int i = 0; i < 3000; ++i) s += "xy";
    s.reserve(9000);
    s.insert(5, "hello");
    s.shrink_to_fit();
    std::string t = s + s;
    EXPECT(t.size() == 12010 && t.substr(5, 5) == "hello");
  });
  Check("large string", [] {
    std::string s(1 << 20, 'a');
    s += s[3];
    s.append(100000, 'b');
    EXPECT(s.size() == 1148577 && s.back() == 'b');
  });
  Check("map", [] {
    std::map<int, std::string> m;
    for (int i = 0; i < 100; ++i) m[i * 7 % 101] = "value";
    m.erase(7);
    EXPECT(m.size() == 99);
  });
  Check("set", [] { std::set<std::string> s{"a", "b", "c"}; EXPECT(s.count("b") == 1); });
  Check("unordered_map", [] {
    std::unordered_map<std::string, int> m;
    for (int i = 0; i < 500; ++i) m[std::to_string(i)] = i;
    m.erase("3");
    EXPECT(m.size() == 499 && m["77"] == 77);
  });
  Check("deque", [] {
    std::deque<long> d;
    for (int i = 0; i < 3000; ++i) d.push_back(i), d.push_front(-i);
    while (d.size() > 10) d.pop_front();
    EXPECT(d.back() == 2999);
  });
  Check("list", [] { std::list<int> l{1, 2, 3}; l.push_front(0); EXPECT(l.size() == 4); });
  Check("unique_ptr", [] {
    auto n = std::make_unique<Node>();
    n->next = std::make_unique<Node>();
    n->next->name = "a name that is too long to be stored inline";
  });
  Check("shared_ptr", [] {
    auto a = std::make_shared<Node>();
    std::shared_ptr<Node> b(new Node);
    std::weak_ptr<Node> w = a;
    EXPECT(w.lock() == a);
  });
  Check("function", [] {
    double big[80] = {1, 2, 3};
    std::function<double()> f = [big] { return big[2]; };
    auto g = f;
    EXPECT(g() == 3);
  });
  Check("array", [] { delete[] new int[100]; delete[] new std::string[10]; });
  Check("aligned", [] {
    std::vector<Wide> v(40);
    v.resize(90);
    EXPECT(reinterpret_cast<std::size_t>(v.data()) % 64 == 0);
    delete new Wide;
    std::list<Wide> l(3);
    std::map<int, Wide> m;
    m[1] = m[2];
    std::deque<Wide> d(20);
    auto shared = std::make_shared<Wide>();
    std::function<double()> f = [w = Wide{}] { return w.v[0]; };
    EXPECT(f() == 0);
  });
  EXPECT(g_wide_new > 0 && g_wide_new == g_wide_delete);
  Check("moved out of a stream", [] {
    std::ostringstream o;
    for (int i = 0; i < 100; ++i) o << "abcdefgh";
    std::string s = std::move(o).str();
    EXPECT(s.size() == 800 && s.substr(792) == "abcdefgh");
  });
  Check("address of the operators", [] {
    std::unique_ptr<void, void (*)(void*)> p(::operator new(10), ::operator delete);
    void* (*make)(std::size_t) = ::operator new;
    ::operator delete(make(30));
  });
  EXPECT(g_null == 0);
  EXPECT(g_foreign == 0);
  long total = g_total;
  std::free(std::malloc(100));
  char* d = strdup("text");
  std::free(d);
  EXPECT(g_total == total);
  return g_bad;
}
