// Both classes have the same definition in another file; they are complete here too.
#include "second.h"
struct Q { int x; struct Inner { int y; }; };
template <class T> concept Complete = requires { sizeof(T); };
static_assert(Complete<P>);
static_assert(Complete<Q>);
static_assert(Complete<Q::Inner>);
template <class T> struct Box { struct Inner { T z; }; };
static_assert(Complete<Box<int>::Inner>);
int a();
int c();
int main() { return a() == 2 && c() == 1 ? 0 : 1; }
