#include "win.h"
typedef struct Inst_T* Inst;
struct Alloc;
enum Res { res_max = 0x7fffffff };
extern "C" { extern Res make_surface(Inst i, Win* w, const Alloc* a, unsigned long* out); }
int from_a(Win* w) { unsigned long s = 0; return int(make_surface(nullptr, w, nullptr, &s)) + int(s); }
