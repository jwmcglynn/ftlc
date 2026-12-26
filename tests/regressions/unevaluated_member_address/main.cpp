// Naming a member function in an unevaluated operand must not instantiate its body, however many files are linked.
#include "map.h"

int other(int (Map<int, int>::Item::*)() const, const Map<int, int>::Item*);

int main() {
  Map<int, Owner<int>> m;
  Map<int, int> n;
  n.it[0].k = 4;
  int size = sizeof(&Map<int, Owner<int>>::Item::pair) > 0 ? 0 : 1;
  return m.it[0].k + size + (n.it[0].*n.iter().f)().a - 4 + other(&Map<int, int>::Item::twice, n.it) - 8;
}
