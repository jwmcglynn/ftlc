#include "second.h"
template <class T> concept CompleteToo = requires { sizeof(T); };
static_assert(CompleteToo<P>);
int c() { return P{1}.x; }
