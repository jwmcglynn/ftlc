#include <termios.h>
#include "shared.h"
#include <cinttypes>
#include <cstring>
int Speed() { return B0 + (B50 > 0 ? 0 : 1) + (ECHO - 8) + (std::strlen(PRId64) ? 0 : 1) + Shared(); }
