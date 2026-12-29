#include "dsp.h"
static decl_mc_fn(sum_c) {
    int s = 0; for (int i = 0; i < w; i++) s += p[i];
#if BITS == 16
    return s > max ? max : s;
#else
    return s;
#endif
}
void fn_name(init)(Mc* c) { c->mc[0] = c->mc[1] = c->one = sum_c; }
int fn_name(run)(Task* t) { const Frame* f = t->f; pixel p[3] = {200, 200, 200}; if (f->line[1] != 300 % (1 << BITS)) return -1;
#if BITS == 16
    return f->dsp->mc.mc[1](p, 3, 500);
#else
    return f->dsp->mc.mc[1](p, 3);
#endif
}
