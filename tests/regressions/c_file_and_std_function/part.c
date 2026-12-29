#include "part.h"
int c_color(enum Color c) { return c == Green ? 20 : 10; }
int c_read(const struct Point* p) { return p->x; }
static int hidden(enum Color c) { return 100 + (int)c; }
color_fn c_get(void) { return hidden; }
