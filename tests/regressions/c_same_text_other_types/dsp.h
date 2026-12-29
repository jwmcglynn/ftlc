// C files compile one source for two pixel types, as dav1d does: "struct Frame" has the same text and other members. The
// forward declaration made all files use the structure of the first one.
#ifndef DSP_H
#define DSP_H
typedef struct Frame Frame;
typedef struct Task Task;
#if BITS == 8
#define SUFFIX
#define fn_name(x) x##_8
typedef unsigned char pixel;
#elif BITS == 16
#define SUFFIX , const int max
#define fn_name(x) x##_16
typedef unsigned short pixel;
#else
#define SUFFIX
typedef void pixel;
#endif
#define decl_mc_fn(name) int (name)(const pixel* p, int w SUFFIX)
typedef decl_mc_fn(*mc_fn);
typedef struct Mc { mc_fn mc[2]; mc_fn one; } Mc;
typedef struct Dsp { Mc mc; } Dsp;
struct Frame { const Dsp* dsp; pixel* line; int bits; };
struct Task { const Frame* f; };
void init_8(Mc* c); void init_16(Mc* c); int run_8(Task*); int run_16(Task*);
#endif
