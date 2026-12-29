#include "map.h"

int other(int (Map<int, int>::Item::*f)() const, const Map<int, int>::Item* i) { return (i->*f)(); }
