// Two headers use one name in an unnamed namespace: one declares it, the other defines it for another file.
#include "declares.h"
namespace {
int f() { return 1; }
}
int other();
int main() { return f() * 10 + other() - 12; }
