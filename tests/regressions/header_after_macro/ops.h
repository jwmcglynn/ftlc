#pragma once
#ifdef WANT_OPERATORS
#define HAVE_OPERATORS
static inline Vec operator+(Vec a, Vec b) { return Vec{a.x + b.x, a.y + b.y}; }
#endif
