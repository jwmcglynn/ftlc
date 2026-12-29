#include "view.h"
#include "box.h"
float sum_in_view() {
  View view{{{4, 0}}};
  return (view.editor.v + Vec{5, 0}).x;
}
