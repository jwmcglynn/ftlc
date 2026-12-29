#if defined(__aarch64__)
#include "operations.h"
int c_operations(void) { return operations(); }
#else
int c_operations(void) { return 0; }
#endif
