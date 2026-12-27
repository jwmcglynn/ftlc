#include "concept.h"
#include "hidden.h"
static_assert(Complete<Hidden>);
static_assert(CompleteBase<Hidden*>);
static_assert(pick(static_cast<Hidden*>(nullptr)) == 1);
int a() { return sizeof(Hidden); }
