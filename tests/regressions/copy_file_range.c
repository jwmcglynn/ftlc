// copy_file_range on Linux: offsets, the end of the file and errors
#define _GNU_SOURCE
#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(void) {
#if defined(__linux__) && !defined(__APPLE__)
    FILE *in = tmpfile(), *out = tmpfile();
    if (!in || !out) return 1;
    fputs("abcdef", in);
    fflush(in);
    off_t from = 2, to = 0;
    ssize_t n = copy_file_range(fileno(in), &from, fileno(out), &to, 3, 0);
    if (n < 0 && errno == ENOSYS) return 0;
    char got[4] = "";
    if (n != 3 || from != 5 || to != 3 || pread(fileno(out), got, 3, 0) != 3 || strcmp(got, "cde")) return 2;
    from = 6;
    if (copy_file_range(fileno(in), &from, fileno(out), &to, 1, 0) != 0) return 3;
    errno = 0;
    if (copy_file_range(-1, NULL, fileno(out), NULL, 1, 0) != -1 || errno != EBADF) return 4;
#endif
    puts("ok");
    return 0;
}
