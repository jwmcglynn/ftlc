#include "public.h"
int start(stream* s, int v) { return s->n + v; }
int only_here(long v) { return (int)v; }
int c_shared(void) { stream s = {0, 2}; return shared_static(&s); }
