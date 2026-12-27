#include "concept.h"
#include "complete.h"
static_assert(Complete<Hidden>);
int Last() { return Hidden().Size(); }
