#include "first.h"
struct Q { int x; struct Inner { int y; }; };
int a() { return P{1}.x + Q{1}.x; }
