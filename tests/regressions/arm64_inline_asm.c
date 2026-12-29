/* The bit-reverse and virtual-timer instructions as Brotli and Abseil write them. */
#include <stdint.h>
#if defined(__aarch64__)
static inline uint64_t reverse(uint64_t v) {
  uint64_t out;
  __asm__("rbit %0, %1\n" : "=r"(out) : "r"(v));
  return out;
}
static inline int64_t ticks(void) {
  int64_t now;
  __asm__ volatile("mrs %0, cntvct_el0" : "=r"(now));
  return now;
}
static inline uint64_t frequency(void) {
  uint64_t hz;
  __asm__("mrs %0, cntfrq_el0" : "=r"(hz));
  return hz;
}
int main(int argc, char** argv) {
  (void)argv;
  int64_t a = ticks();
  for (volatile int i = 0; i < 100000; ++i) {}
  if (ticks() <= a) return 1;
  if (frequency() < 1000000 || frequency() > 10000000000u) return 4;
  if (reverse((uint64_t)argc) != 0x8000000000000000u) return 2;
  return reverse(0x00000000000000F1u) == 0x8F00000000000000u ? 0 : 3;
}
#else
int main(void) { return 0; }
#endif
