// <sys/personality.h> declares personality() and its flags; benchmark libraries use it to find out whether addresses
// are random.
#if defined(__linux__)
#include <cerrno>
#include <sys/personality.h>
#endif

int main() {
#if defined(__linux__)
    int was = personality(0xffffffff);
    if (was == -1) return 1;
    int before = personality(was | ADDR_NO_RANDOMIZE);
    if (before == -1 && errno == EPERM) return 0;  // containers may forbid the change
    if (before != was) return 2;
    int now = personality(0xffffffff);
    if (now != (was | ADDR_NO_RANDOMIZE)) return 3;
#endif
    return 0;
}
