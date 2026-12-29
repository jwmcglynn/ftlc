// Crash handlers print the stack through <execinfo.h>. FTLC knows at least the calling frame. On macOS the system writes
// the lines.
#include <execinfo.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
__attribute__((noinline)) int capture(void** frames, int size) { return backtrace(frames, size); }
int main() {
  void* frames[8] = {};
  int n = capture(frames, 8);
  if (n < 1 || !frames[0] || backtrace(frames, 0) != 0) return 1;
  char want[64], got[64] = {};
#ifdef __APPLE__
  snprintf(want, sizeof want, "0x%016lx", (unsigned long)frames[0]);
#else
  snprintf(want, sizeof want, "[%p]", frames[0]);
#endif
  char** names = backtrace_symbols(frames, n);
  if (!names || !strstr(names[0], want)) return 2;
  free(names);
  int fd[2];
  if (pipe(fd)) return 3;
  void* fixed[] = {(void*)0x10, (void*)0xfedcba9876543210ul};
  backtrace_symbols_fd(fixed, 2, fd[1]);
  close(fd[1]);
  if (read(fd[0], got, sizeof got - 1) < 1) return 4;
#ifdef __APPLE__
  return strstr(got, "0x0000000000000010") ? 0 : 5;
#endif
  return strcmp(got, "[0x10]\n[0xfedcba9876543210]\n") ? 5 : 0;
}
