#include "win.h"
struct Inst_T;
typedef Inst_T* Inst;
struct Alloc { void* user; };
enum Res { ok, bad, other = 0x7fffffff };
extern "C" { Res make_surface(Inst i, Win* w, const Alloc* a, unsigned long* out); }
int from_b(Win* w) { unsigned long s = 0; Alloc a{}; return int(make_surface(nullptr, w, &a, &s)) + int(s); }
int from_a(Win* w);
int main() { Win* w = make_win(); return from_a(w) == 8 && from_b(w) == 8 ? 0 : 1; }
