// Both classes have the same definition in another file; they are complete here too.
#include "second.h"
struct Q { int x; };
template <class T> concept Complete = requires { sizeof(T); };
static_assert(Complete<P>);
static_assert(Complete<Q>);
int a();
int c();
int main() { return a() == 2 && c() == 1 ? 0 : 1; }
