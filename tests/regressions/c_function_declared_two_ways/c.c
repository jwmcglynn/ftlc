#include "win.h"
struct Win { int n; };
typedef void* Inst;
typedef struct Alloc Alloc;
typedef enum Res { zero, one } Res;
static struct Win the_win = {7};
Win* make_win(void) { return &the_win; }
Res make_surface(Inst i, Win* w, const Alloc* a, unsigned long* out) { *out = (unsigned long)w->n; return one; }
