#include "hidden.h"
#include "concept.h"
static_assert(Complete<Hidden>);
static_assert(CompleteBase<Hidden*>);
static_assert(pick(static_cast<Hidden*>(nullptr)) == 1);
int a();
int b();
int main() { return a() == 16 && b() == 1 ? 0 : 1; }
