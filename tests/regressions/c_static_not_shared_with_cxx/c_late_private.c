typedef struct stream_s { char* msg; int n; } stream;
static int start(stream* s, int v) { return s->n + v + 200; }
int late_private_result(void) { stream s = {0, 1}; return start(&s, 1); }
