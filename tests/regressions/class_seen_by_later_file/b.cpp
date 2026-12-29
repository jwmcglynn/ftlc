// The answer of a.cpp must not hold here, and the one from here must not hold in c.cpp.
#include "concept.h"
static_assert(!Complete<Hidden>);
static_assert(!CompleteBase<Hidden*>);
static_assert(pick(static_cast<Hidden*>(nullptr)) == 2);
static_assert(pick_all(0, static_cast<int*>(nullptr), static_cast<Hidden*>(nullptr)) == 2);
int b() { return 1; }
