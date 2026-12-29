#include "wrapper.h"
#undef ECHO
#include <termios.h>
enum { ECHO = 5 };
int c() { return ECHO; }
