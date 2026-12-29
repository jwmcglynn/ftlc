extern "C" unsigned third(unsigned);
extern "C" int sizes(void);
typedef int v4 __attribute__((vector_size(16)));
struct tight { char c; int v; } __attribute__((packed));
int main() {
  v4 a = {1, 2, 3, 4};
  a += a;
  return third(1) == 3 && sizes() == 532 && a[2] == 6 && sizeof(tight) == 5 ? 0 : 1;
}
