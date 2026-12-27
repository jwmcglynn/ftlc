#include "first.h"
struct Q { int x; struct Inner { int y; }; };
template <class T> struct Box { struct Inner { T z; }; };
int a() { Box<int>::Inner i{0}; return i.z + P{1}.x + Q{1}.x; }
