#include "concept.h"
#include "hidden.h"
static_assert(Complete<Hidden>);
int a() { return sizeof(Hidden); }
