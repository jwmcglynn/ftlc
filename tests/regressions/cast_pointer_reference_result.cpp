// Calls through a cast function pointer that return references: to classes, to numbers, and with many functions.
#include <utility>
struct Base { int b = 1; };
struct Derived : Base { int d = 3; };
Derived derived;
long number = 9;
int many[40];
Derived& derived_of(void*) { return derived; }
int& int_of(Derived* p) { return p->d; }
long& long_of(void*) { return number; }
template <int N> int& element(int* p) { return p[N]; }
using Element = unsigned& (*)(void*);
template <int... N> bool all(int* p, std::integer_sequence<int, N...>) {
  Element fs[] = {reinterpret_cast<Element>(&element<N>)...};
  int bad = 0;
  ((bad += static_cast<void*>(&fs[N](p)) != p + N), ...);
  return !bad;
}
struct Size {
  Size(long a, long b) : w(a), h(b) {}
  long w, h;
};
Size size_of(void*) { return {4, 5}; }
using Any = void (*)();
Any find(int which) { return which ? reinterpret_cast<Any>(&size_of) : reinterpret_cast<Any>(&long_of); }
int main() {
  // Functions of one signature apart from the result: a class, and references.
  if (reinterpret_cast<Size (*)(const void*)>(find(1))(nullptr).h != 5) return 6;
  if (&reinterpret_cast<unsigned long& (*)(const void*)>(find(0))(nullptr) != static_cast<void*>(&number)) return 7;
  auto b = reinterpret_cast<Base& (*)(void*)>(&derived_of);
  if (&b(nullptr) != &derived) return 1;
  auto c = reinterpret_cast<const Derived& (*)(const void*)>(&derived_of);
  if (c(nullptr).d != 3) return 2;
  auto k = reinterpret_cast<const long& (*)(const void*)>(&long_of);
  if (&k(nullptr) != &number) return 3;
  auto u = reinterpret_cast<unsigned& (*)(void*)>(&int_of);
  u(&derived) = 8;
  if (derived.d != 8) return 4;
  return all(many, std::make_integer_sequence<int, 40>()) ? 0 : 5;
}
