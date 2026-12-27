#include "shared.h"
int plain(const std::vector<int>&);
int main() { std::vector<int> v{1}; int n = plain(v) - 2; try { At(v, 9); n += 1; } catch (...) {} try { TAt(v, 9); n += 2; } catch (...) {} return n; }
