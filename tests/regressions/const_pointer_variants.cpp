// A pointer to const built after its mutable twin does not take over the twin's const form.
#include <variant>
struct D { int n; };
template <class T> int read(const T& v) { return v->n; }
int main() {
  std::variant<int, D> mut = D{3};
  const std::variant<int, D> fixed = D{4};
  return read(std::get_if<D>(&mut)) == 3 && read(std::get_if<D>(&fixed)) == 4 ? 0 : 1;
}
