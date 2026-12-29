// steady_clock must see intervals much shorter than a microsecond.
#include <chrono>
#include <cstdio>

int main() {
  using clock = std::chrono::steady_clock;
  long least = 1000000;
  clock::time_point last = clock::now();
  for (int i = 0; i < 100000; i++) {
    clock::time_point now = clock::now();
    if (now < last) return puts("the clock went back"), 1;
    long step = (now - last).count();
    if (step > 0 && step < least) least = step;
    last = now;
  }
#if defined(__linux__) || defined(__APPLE__)
  if (least >= 1000) return printf("the smallest step is %ld ns\n", least), 1;
#endif
}
