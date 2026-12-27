// This file does not include complete.h, so the class is incomplete here.
#include "concept.h"
template <class T> concept CompleteHere = requires { sizeof(T); };
static_assert(!CompleteHere<Hidden>);
static_assert(CompleteHere<int>);
static_assert(!Complete<Hidden>);
int First();
int Last();
int main() { return First() == 16 && Last() == 16 ? 0 : 1; }
