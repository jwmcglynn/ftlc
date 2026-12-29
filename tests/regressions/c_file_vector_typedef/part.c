/* A GNU vector typedef and a packed struct in a C file linked with a C++ file. */
typedef unsigned short v8 __attribute__((vector_size(16)));
struct packed { char c; int v; } __attribute__((packed));
struct aligned { char c; } __attribute__((aligned(32)));
unsigned third(unsigned a) {
  v8 x = {1, 2, 3, 4, 5, 6, 7, 8};
  v8 y = x >> 1;
  return y[3] + a;
}
int sizes(void) { return (int)sizeof(struct packed) * 100 + (int)sizeof(struct aligned); }
