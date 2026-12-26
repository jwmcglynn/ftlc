// sysconf knows the smallest thread stack.
#include <limits.h>
#include <unistd.h>
int main() { return sysconf(_SC_THREAD_STACK_MIN) >= 16384 ? 0 : 1; }
