// A class of a namespace has the name of a global one that only the other file includes ("redefinition of R").
namespace N {
#include "second.h"
}
using namespace N;
int g(){ N::R r{2,3}; Node n{4,&r}; return n.y+n.r->c; }
int f();
int h();
namespace N {
int install(int s);
}
int main() { return f() == 1 && g() == 7 && h() == 0 && N::install(10) == 0 ? 0 : 1; }
