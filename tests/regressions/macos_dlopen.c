/* The dl functions are the system's on macOS, for functions and for variables. */
#if defined(__APPLE__)
#include <dlfcn.h>
#include <stdio.h>
#include <string.h>
int main(void) {
  int (*absolute)(int) = (int (*)(int))dlsym(RTLD_DEFAULT, "abs");
  if (!absolute || absolute(-7) != 7) return 1;
  const char* foundation = "/System/Library/Frameworks/Foundation.framework/Foundation";
  void* lib = dlopen(foundation, RTLD_NOW | RTLD_LOCAL);
  if (!lib) return printf("%s\n", dlerror()), 2;
  void** key = (void**)dlsym(lib, "NSLocalizedDescriptionKey");
  if (!key || !*key) return 3;
  if (!dlopen(foundation, RTLD_LAZY | RTLD_NOLOAD)) return 4;
  Dl_info info;
  if (!dladdr((void*)key, &info) || !strstr(info.dli_fname, "Foundation")) return 5;
  if (dlopen("/no/such/library.dylib", RTLD_LAZY) || !dlerror()) return 6;
  if (dlsym(RTLD_DEFAULT, "no_such_name_anywhere") || !dlerror()) return 7;
  if (dlsym(RTLD_DEFAULT, "exsltRegisterAll")) return 8;
  void* xslt = dlopen("/usr/lib/libexslt.dylib", RTLD_LAZY);
  if (!xslt || !dlsym(RTLD_DEFAULT, "exsltRegisterAll")) return 9;
  return dlclose(xslt) || dlclose(lib);
}
#else
int main(void) { return 0; }
#endif
