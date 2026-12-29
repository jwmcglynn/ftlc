// dl_iterate_phdr reports this program: one of its loaded segments holds main. getlogin_r works or says why not.
#if defined(__linux__)
#include <link.h>
#include <stdint.h>
#include <sys/syscall.h>
#include <unistd.h>
int main();
static int visit(struct dl_phdr_info* info, size_t size, void* found) {
  uintptr_t at = reinterpret_cast<uintptr_t>(__builtin_return_address(0));
  for (int i = 0; i < info->dlpi_phnum; ++i) {
    const ElfW(Phdr)& p = info->dlpi_phdr[i];
    if (p.p_type == 1 && at - info->dlpi_addr >= p.p_vaddr && at - info->dlpi_addr < p.p_vaddr + p.p_memsz)
      *static_cast<int*>(found) = 1;
  }
  return size >= sizeof(*info) ? 7 : 8;
}
int main() {
  int found = 0;
  if (dl_iterate_phdr(visit, &found) != 7 || !found) return 1;
  char name[256] = {};
  int code = getlogin_r(name, sizeof name);
  if ((code == 0) != (name[0] != 0)) return 2;
  return syscall(SYS_tkill, syscall(SYS_gettid), 0) == 0 ? 0 : 3;
}
#else
int main() { return 0; }
#endif
