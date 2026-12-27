#include <termios.h>
#undef ECHO
#include "wrapper.h"
int a();
int b();
int c();
#ifdef ECHO
#error "the macro is back"
#endif
int main() { return a() == b() && c() == 5 ? 0 : 1; }
