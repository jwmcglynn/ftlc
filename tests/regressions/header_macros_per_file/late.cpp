// The header comes from another header, after the name was used.
inline int before() { int B50 = 3; return B50; }
#include "wrapper.h"
#include "shared.h"
int Late() { return before() - 3 + (B50 != 3 ? 0 : 1) + B0 + Shared(); }
