#include "factory.h"
static int number(int) { return 1000; }
Registry& registry() { static Registry r; return r; }
static int run(MetaFactory* m) { return m->make()->make()->get(); }
int main() { return run(registry().first) == 8 && run(registry().second) == 22 && number(0) == 1000 ? 0 : 1; }
