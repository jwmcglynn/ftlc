// A member template hides a namespace-scope alias template of the same name.
template <class T> struct Box {};
template <class T> using storage = Box<T>;

template <class T> struct View {
  T* p = nullptr;
  template <int I> void storage(T& e) { p = &e; }
  void set(T& e) { storage<0>(e); }
};

int main() {
  int x = 7;
  View<int> v;
  v.set(x);
  return *v.p - 7;
}
