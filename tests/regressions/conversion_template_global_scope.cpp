// A conversion function template may name its target from the global scope.
#include <type_traits>
namespace n {
template <class T> struct Box { T v; };
}
struct Plain {
  template <class T> operator n::Box<T>() const { return {T(1)}; }
};
struct Global {
  template <class T> operator ::n::Box<T>() const { return {T(2)}; }
};
template <class D> struct Base {
  template <class T> operator ::n::Box<T>() const { return {T(3)}; }
};
struct Derived : Base<Derived> {};

int main() {
  static_assert(std::is_convertible<Plain, n::Box<int>>::value);
  static_assert(std::is_convertible<Global, n::Box<int>>::value);
  static_assert(std::is_convertible<Derived, n::Box<int>>::value);
  n::Box<int> a = Global();
  n::Box<long> b = Derived();
  return a.v == 2 && b.v == 3 ? 0 : 1;
}
