// A member function called only through a pointer to member can be defined in a later file.
#include "shape.h"
template <class T, class Base, class Arg> static void set(T& t, void (Base::*setter)(Arg), Arg v) {
  (t.*setter)(v);
}
double parse(Gradient g, Line l, std::optional<double> v) {
  set(g, &Gradient::set_x, v);
  set(l, &Line::set_x, v);
  return g.x + l.x;
}
int main() { return parse({}, {}, 2.0) == 8 ? 0 : 1; }
