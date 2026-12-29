// A class that converts to a function pointer makes a std::function only when that pointer takes the call.
#include <functional>
struct Tag;
struct Other {
  using Pointer = int (*)(Tag, int);
  operator Pointer() const { return nullptr; }
};
static int triple(int n) { return 3 * n; }
struct Same {
  using Pointer = int (*)(int);
  operator Pointer() const { return triple; }
};
static int pick(const std::function<int(int)>&) { return 1; }
static int pick(int (*)(Tag, int)) { return 2; }
static int use(const std::function<int(int)>& f) { return f(7); }
int main() {
  if (pick(Other{}) != 2) return 1;
  if (pick(Same{}) != 1) return 2;
  return use(Same{}) - 21;
}
