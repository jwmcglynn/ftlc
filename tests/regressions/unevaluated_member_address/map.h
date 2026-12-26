#pragma once
template <class T> struct Owner {
  T* p;
  explicit Owner(T* q = nullptr) : p(q) {}
  Owner(const Owner&) = delete;
  Owner(Owner&& o) : p(o.p) { o.p = nullptr; }
};
template <class A, class B> struct Pair {
  A a;
  B b;
  Pair(A x, B y) : a(x), b(y) {}
};
template <class F> struct Mapped { F f; };
template <class F> Mapped<F> mapped(F f) { return {f}; }

template <class K, class V> struct Map {
  struct Item {
    K k;
    V v;
    Item() : k(), v() {}
    Pair<K, V> pair() const { return Pair<K, V>(k, v); }
    K twice() const { return k * 2; }
  };
  Item it[2];
  auto iter() const -> decltype(mapped(&Item::pair)) { return mapped(&Item::pair); }
};
