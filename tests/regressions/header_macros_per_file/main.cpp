// This file does not include termios.h or netdb.h, so their macros are ordinary names here.
#include "shared.h"
enum { B0 = 7, ECHO = 8, h_addr = 9 };
int Speed();
int Late();
int main() { return B0 + ECHO + h_addr == 24 && Speed() == 0 && Late() == 0 && Shared() == 1 ? 0 : 1; }
