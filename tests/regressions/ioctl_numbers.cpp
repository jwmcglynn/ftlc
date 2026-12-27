#include <sys/ioctl.h>
#include <termios.h>
struct S { short a[4]; };
int main() {
#ifdef __APPLE__
  return _IOR(116, 104, S) == 0x40087468 && _IO(116, 97) == 0x20007461 && _IOWR(1, 2, int) == 0xc0040102 ? 0 : 1;
#else
  return _IOR(116, 104, S) == 0x80087468 && _IO(116, 97) == 0x7461 && _IOWR(1, 2, int) == 0xc0040102 ? 0 : 1;
#endif
}
