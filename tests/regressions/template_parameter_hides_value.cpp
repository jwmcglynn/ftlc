// A template parameter hides a global value of the same name when a declaration is told from a variable.
#include <type_traits>

enum Mark { A, T };
const int U = 2;

template <class From, class To> struct Convertible {
  template <typename T> static void accept(T);
  template <typename T> static T make();
  template <typename T, typename = decltype(accept<To>(make<T>()))> static std::true_type test(int);
  template <typename T> static std::false_type test(...);
  static constexpr bool value = decltype(test<From>(0))::value;
};
template <typename U> void declared(U);
template <int U> int sized(U);

struct None {};
int main() {
  if (!Convertible<int, long>::value || Convertible<None, long>::value) return 1;
  static_assert(std::is_void_v<decltype(declared<int>(1))>);
  if (sized<5> != 5) return 2;
  return T + U == 3 ? 0 : 3;
}
