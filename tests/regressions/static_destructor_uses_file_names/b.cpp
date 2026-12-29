#include "h.h"
#include <cstdlib>
B* last;
static int number(int) { return 99; }
struct Check { ~Check() { _Exit(last && last->get() == 3 && number(0) == 99 ? 0 : 1); } };
int main() { static Check c; touch(); return 1; }
