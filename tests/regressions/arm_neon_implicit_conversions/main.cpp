extern "C" int first(void);
extern "C" int second(void);
#if defined(__aarch64__)
#include "conversions.h"

static int kind(int8x8_t) { return 1; }
static int kind(uint8x8_t) { return 2; }

int main() {
    if (kind(vdup_n_s8(0)) != 1 || kind(vdup_n_u8(0)) != 2) return 9;
    if (int r = conversions()) return r;
    if (int r = first()) return 10 + r;
    if (int r = second()) return 20 + r;
}
#else
int main() { return first() + second(); }
#endif
