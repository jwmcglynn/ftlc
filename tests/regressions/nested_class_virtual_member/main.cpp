// The virtual members of a class nested in a class template are instantiated only if the class is constructed.
#include <memory>

template <class T> struct Default {
  struct Producer {
    virtual ~Producer() = default;
    virtual T make() = 0;
  };
  struct Fixed : Producer {
    explicit Fixed(T v) : value(v) {}
    T make() override { return value; }
    const T value;
  };
  static void set(T v) { producer = new Fixed(v); }
  static T get() { return producer ? producer->make() : T(); }
  static Producer* producer;
};
template <class T> typename Default<T>::Producer* Default<T>::producer = nullptr;

int other();
int main() {
  if (Default<std::unique_ptr<int>>::get()) return 1;
  Default<int>::set(3);
  return Default<int>::get() - other();
}
