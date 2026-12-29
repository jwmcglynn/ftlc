// alignas after an attribute and an access specifier applies to the whole declaration.
#include <array>
#include <cstddef>
template <class T> struct Manual {
 private:
  [[no_unique_address]] alignas(T) std::array<std::byte, sizeof(T)> bytes;
};
template <class T> struct Fixed { [[no_unique_address]] alignas(16) std::array<std::byte, sizeof(T)> bytes; };
int main() { return alignof(Manual<double>) == alignof(double) && alignof(Fixed<int>) == 16 ? 0 : 1; }
