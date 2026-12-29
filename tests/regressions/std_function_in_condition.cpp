// A condition may declare a std::function; it lives through both branches.
#include <functional>
#include <memory>
#include <utility>
struct Impl { std::function<void()> hook; };
struct Device {
  std::unique_ptr<Impl> impl = std::make_unique<Impl>();
  int submit() {
    if (std::function<void()> hook = std::exchange(impl->hook, nullptr)) {
      hook();
      return 1;
    }
    return 0;
  }
};
int main() {
  Device d;
  auto count = std::make_shared<int>(0);
  d.impl->hook = [count] { ++*count; };
  if (!d.submit() || d.submit() || *count != 1 || count.use_count() != 1) return 1;
  int turns = 0;
  std::function<int()> next = [&] { return ++turns; };
  while (std::function<int()> f = turns < 3 ? next : nullptr) f();
  if (int k = 2; std::function<int(int)> f = [k](int n) { return n * k; }) turns += f(4);
  return turns - 11;
}
