// <sys/syscall.h> has to name copy_file_range: programs that carry their own wrapper of it call the kernel directly.
#include <cstdio>
#if defined(__linux__)
#include <sys/syscall.h>
#include <unistd.h>
#include <cerrno>
static_assert(SYS_copy_file_range == __NR_copy_file_range);
#endif

int main() {
#if defined(__linux__)
    // A bad descriptor shows that this is the right call: EBADF, and not ENOSYS or a success.
    long r = syscall(SYS_copy_file_range, -1, nullptr, -1, nullptr, 1, 0u);
    if (r != -1 || errno != EBADF) {
        std::printf("r=%ld errno=%d\n", r, errno);
        return 1;
    }
#endif
    return 0;
}
