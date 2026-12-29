#if defined(__aarch64__)
#include "conversions.h"
int first(void) { return conversions(); }
#else
int first(void) { return 0; }
#endif
