// A call through a cast function pointer that returns a class does not consider functions that return another class.
#include <array>
#include <cstdint>
struct Size { Size() = default; Size(long w, long h) : width(w), height(h) {} long width = 0, height = 0; };
struct Small { int n; };
inline std::array<uint8_t, 4> texel(uint32_t x, uint32_t y) { return {uint8_t(x), uint8_t(y), 0, 1}; }
Size size_of(const void* p, void*) { return {*static_cast<const int*>(p), 2}; }
Small small_of(const void* p, const void*) { return {*static_cast<const int*>(p) + 1}; }
template <class F> int sum(F f) { auto t = f(3, 4); return t[0] + t[1]; }
void (*generic(int which))() {
  return which ? reinterpret_cast<void (*)()>(&size_of) : reinterpret_cast<void (*)()>(&small_of);
}
struct Base { int b = 1; };
struct Derived : Base { int d = 3; };
Derived derived;
Derived& derived_of(void*) { return derived; }
int& int_of(Derived* p) { return p->d; }
template <class R, class... A> R send(int which, A... args) {
  using Proc = R (*)(A...);
  return reinterpret_cast<Proc>(generic(which))(args...);
}
int main() {
  int n = 5;
  if (sum(texel) != 7) return 1;
  Size s = send<Size, const void*, void*>(1, &n, nullptr);
  if (s.width != 5 || s.height != 2) return 2;
  Base& (*base)(void*) = reinterpret_cast<Base& (*)(void*)>(&derived_of);
  if (base(nullptr).b != 1) return 3;
  const Derived& (*same)(const void*) = reinterpret_cast<const Derived& (*)(const void*)>(&derived_of);
  if (same(nullptr).d != 3) return 4;
  unsigned& (*bits)(void*) = reinterpret_cast<unsigned& (*)(void*)>(&int_of);
  if (bits(&derived) != 3) return 5;
  return send<Small, const void*, const void*>(0, &n, nullptr).n - 6;
}
