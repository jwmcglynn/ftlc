// Only another file calls the factories, as in gtest's parameterized tests. The class that they create in the end must
// still see the functions of this file.
#include "factory.h"
static int number(int v) { return v; }
namespace n {
namespace { int text(int v, int more = 1) { return v + more; } }
class First : public Test { int v = number(3) + text(4); public: int get() override { return v; } };
class Second : public Test { int v; public: Second() : v(text(20)) {} int get() override { return v + number(1); } };
}
static int added = (registry().first = new MetaFactoryOf<n::First>(), registry().second = new MetaFactoryOf<n::Second>(), 0);
