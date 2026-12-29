// The destructor of a class template may repeat the template's arguments, as Apple's metal-cpp writes it.
template <class T> struct Box {
  int* gone;
  explicit Box(int* g);
  ~Box();
};
template <class T, class U> struct Pair {
  int* gone;
  ~Pair();
};
template <class T> struct Bin {
  int* gone;
  ~Bin();
};
template <class T> Box<T>::Box(int* g) : gone(g) {}
template <class T> inline Box<T>::~Box<T>() __attribute__((no_sanitize("undefined"))) { ++*gone; }
template <class T, class U> Pair<T, U>::~Pair<T, U>() { *gone += 10; }
template <class T> Bin<T>::~Bin<T>() { *gone += 100; }
// The region of the pragma starts where it is written, although tokens before it went away.
#if defined(__x86_64__)
#include <immintrin.h>
#pragma GCC push_options
#pragma GCC target("avx2")
int wide(const int* p) { return _mm256_extract_epi32(_mm256_add_epi32(_mm256_loadu_si256((const __m256i*)p), _mm256_set1_epi32(1)), 7); }
#pragma GCC pop_options
#else
int wide(const int* p) { return p[7] + 1; }
#endif
int main(int argc, char**) {
  int gone = 0, v[8] = {0, 0, 0, 0, 0, 0, 0, 6};
  { Box<int> a(&gone); Box<char> b(&gone); Pair<int, Box<int>*> c{&gone}; Bin<Bin<int>*> d{&gone}; }
  if (argc > 5 && wide(v) != 7) return 1;
  return gone - 112;
}
