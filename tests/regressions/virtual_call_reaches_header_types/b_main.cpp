// Only this file calls the virtual functions, and it does not read square.h. The template members that they use, with
// bodies outside their classes, must still find the types of that header when a C file follows.
#include "late.h"
#include "shape.h"
int main() {
  Shape* s = make();
  return s->area() == 4 && s->sides() == 4 ? 0 : 1;
}
