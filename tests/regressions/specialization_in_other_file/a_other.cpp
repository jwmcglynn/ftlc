#include <functional>

namespace own {
template <class T> struct shared_ptr {
  T* p;
};
}  // namespace own
namespace std {
template <class T> struct hash<own::shared_ptr<T>> {
  size_t operator()(const own::shared_ptr<T>&) const noexcept { return 42; }
};
}  // namespace std

int other() { return int(std::hash<own::shared_ptr<int>>{}({nullptr})); }
