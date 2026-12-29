// The macro comes from the wrapper, which a.cpp read when termios.h was already included.
#include "wrapper.h"
int b() { return ECHO; }
