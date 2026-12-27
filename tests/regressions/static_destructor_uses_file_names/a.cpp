// Only the destructor of a static object creates D<X>, whose function needs a name of this file.
#include "h.h"
static int number(int v) { return v; }
struct X { int v() { return number(3); } };
void touch() { static Holder<X> h; }
