// A private copy of a library: the names are those of the public one, but static, and the struct differs a little.
typedef struct stream_s { char* msg; int n; } stream;
static int start(stream* s, int v);
static int only_here(int v) { return v + 1000; }
int start(stream* s, int v) { return s->n + v + 100; }
int private_result(void) { stream s = {0, 1}; return start(&s, 1) + only_here(0); }
