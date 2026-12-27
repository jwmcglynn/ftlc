// Read both with and without the macros of termios.h.
#ifdef B0
static int Shared() { return 0; }
#else
static int Shared() { return 1; }
#endif
