#include <csignal>
struct sigaction before;
int h() { return before.sa_flags; }
