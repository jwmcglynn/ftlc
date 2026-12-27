#include "public.h"
int call();
int main() {
  stream s = {nullptr, 4};
  if (private_result() != 1102) return 1;
  if (late_private_result() != 202) return 2;
  if (call() != 253) return 3;
  if (start(&s, 1) != 5 || shared_static(&s) != 12 || c_shared() != 6) return 4;
  return 0;
}
