// A noexcept-specifier and a trailing return type that instantiates a class with its own members.
template <class A> struct Holder {
  A a;
  Holder(A x) : a(x) {}
};
template <class F> struct Mapped { F f; };
template <class F> Mapped<F> mapped(F f) { return {f}; }
template <class K> struct Map {
  struct Item {
    K k;
    Holder<K> held() const { return Holder<K>(k); }
  };
  Item it[2];
  auto iter() const noexcept(noexcept(mapped(&Item::held))) -> decltype(mapped(&Item::held)) { return mapped(&Item::held); }
};
int main() {
  Map<int> m{};
  m.it[0].k = 5;
  static_assert(!noexcept(m.iter()));
  return (m.it[0].*m.iter().f)().a - 5;
}
