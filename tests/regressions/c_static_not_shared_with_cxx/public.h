#pragma once
#ifdef __cplusplus
extern "C" {
#endif
typedef struct stream_s { const char* msg; int n; } stream;
extern int start(stream* s, int v);
extern int only_here(long v);
int private_result(void);
int late_private_result(void);
int c_shared(void);
static inline int shared_static(stream* s) { return s->n * 3; }
#ifdef __cplusplus
}
#endif
