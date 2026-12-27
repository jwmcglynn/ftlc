// A second include of the header does not bring back a macro that this file undefined.
#include <termios.h>
#undef ECHO
#include "again.h"
enum { ECHO = 5 };
int other();
int main() { return ECHO - 5 + other(); }
