// The answer of a.cpp must not hold here, and the one from here must not hold in c.cpp.
#include "concept.h"
static_assert(!Complete<Hidden>);
int b() { return 1; }
