// The kernel's fixed-width types and the macros that build ioctl numbers.
#if defined(__linux__)
#include <linux/types.h>
#include <sys/ioctl.h>
struct Payload {
  __u32 a;
  __u64 b;
};
int main() {
  if (sizeof(__u64) != 8 || sizeof(__s16) != 2) return 1;
  if (_IO('$', 0) != 0x2400u) return 2;
  if (_IOR('j', 0x11, __u8) != 0x80016a11u) return 3;
  return _IOWR('$', 7, Payload) == 0xc0102407u && _IOW('$', 4, __u64) == 0x40082404u ? 0 : 4;
}
#else
int main() { return 0; }
#endif
