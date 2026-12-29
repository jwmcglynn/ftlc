#pragma once
#if defined(WANT_OPERATORS) && !defined(HAVE_OPERATORS)
#error "WANT_OPERATORS must be defined before vec.h"
#endif
struct Box {
  Vec a, b;
};
