#include "editor.h"
#include "box.h"
float sum() {
  Box box{{2, 0}, {3, 0}};
  return (box.a + box.b).x;
}
