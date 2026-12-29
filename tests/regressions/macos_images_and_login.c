/* The loaded images, the login name and the thread register, as Tracy and its libbacktrace and rpmalloc use them. */
#if defined(__APPLE__)
#include <mach-o/dyld.h>
#include <mach/vm_statistics.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>
int main(void) {
  uintptr_t thread;
  __asm__ volatile("mrs %0, tpidrro_el0" : "=r"(thread));
  if (!thread) return 1;
  unsigned n = _dyld_image_count();
  if (n < 2 || !strlen(_dyld_get_image_name(0))) return 2;
  if (*(const uint32_t*)_dyld_get_image_header(0) != 0xfeedfacfu) return 3;
  if (_dyld_get_image_vmaddr_slide(0) & 4095) return 4;
  char name[256] = {0};
  int code = getlogin_r(name, sizeof name);
  if ((code == 0) != (name[0] != 0)) return 5;
  return VM_FLAGS_SUPERPAGE_SIZE_2MB == 2 << 16 && VM_MAKE_TAG(240U) == 240u << 24 ? 0 : 6;
}
#else
int main(void) { return 0; }
#endif
