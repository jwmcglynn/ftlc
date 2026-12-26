#include "shared.h"
namespace w {
namespace {
A make(const A& a) { return {helper(a.v) + 10}; }
}
int first() { return make({1}).v; }
}
