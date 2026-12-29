// A partial specialization written in one source file is not used, or read again, in another.
#include <functional>
#include <memory>

int other();
int main() {
  int x = 0;
  std::shared_ptr<int> p;
  if (std::hash<int*>{}(&x) != std::hash<int*>{}(&x)) return 1;
  if (std::hash<std::shared_ptr<int>>{}(p) != std::hash<std::shared_ptr<int>>{}(p)) return 2;
  return other() == 42 ? 0 : 3;
}
