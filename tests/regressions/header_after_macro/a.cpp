// Here vec.h is read before editor.h defines the macro, so editor.h means something else than in the other files.
#include "vec.h"
#include "view.h"
float sum();
float sum_in_view();
int main() {
  View view{{{1, 2}}};
  return sum() == view.editor.v.x + 4 && sum_in_view() == 9 ? 0 : 1;
}
