#include "shared.h"
namespace w {
namespace {
A make(const A& a) { return {helper(a.v) + 20}; }
}
int second() { return make({1}).v; }
}
