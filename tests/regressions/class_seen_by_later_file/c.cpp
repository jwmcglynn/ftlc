#include "hidden.h"
#include "concept.h"
static_assert(Complete<Hidden>);
int a();
int b();
int main() { return a() == 16 && b() == 1 ? 0 : 1; }
