// A single-header library in the style of stb: the including file picks static or external linkage.
#ifndef LIB_H
#define LIB_H
#ifdef LIB_STATIC
#define LIBDEF static
#else
#define LIBDEF extern
#endif
#ifdef __cplusplus
extern "C" {
#endif
LIBDEF int lib_kind(int x);
LIBDEF int lib_twice(int x);
#ifdef __cplusplus
}
#endif
LIBDEF int cxx_kind(int x);
#ifdef LIB_IMPLEMENTATION
#ifdef LIB_SMALL
#define LIB_ADD 1
#else
#define LIB_ADD 2
#endif
// No storage class here: these keep the linkage of the declarations above.
int lib_kind(int x) { return x + LIB_ADD; }
int lib_twice(int x) { return lib_kind(lib_kind(x)); }
int cxx_kind(int x) { return x + 10 * LIB_ADD; }
#endif
#endif
