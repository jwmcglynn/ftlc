/* A thread runs on the memory that pthread_attr_setstack gives it, and its variables start as usual. */
#include <pthread.h>
#include <string.h>
enum { size = 1 << 20 };
static _Alignas(16384) unsigned char stacks[2][size + 65536];
static _Thread_local int counter = 7;
static int inside(void* p, unsigned char* stack) { return (unsigned char*)p >= stack && (unsigned char*)p < stack + size; }
__attribute__((noinline)) static int deep(int n, volatile char* caller) {
  volatile char block[1024];
  for (int i = 0; i < 1024; i++) block[i] = (char)n;
  if (n) deep(n - 1, block);
  return caller[5] += block[5];
}
static void* run(void* stack) {
  char here;
  if (!inside(&here, stack)) return "the thread is not on its stack";
  if (counter++ != 7) return "a thread variable has an old value";
#if defined(__linux__)
  pthread_attr_t attr;
  void* low;
  size_t n;
  if (pthread_getattr_np(pthread_self(), &attr) || pthread_attr_getstack(&attr, &low, &n)) return "no attributes";
  if (low != stack || n > size || !inside((char*)low + n - 1, stack)) return "the attributes have another stack";
#endif
  volatile char first[8] = {0};
  deep(200, first);
  return 0;
}
static int used(unsigned char* stack) {
  int n = 0;
  while (n < size && stack[n] == 0xa5) n++;
  return size - n;
}
int main(void) {
  for (int round = 0; round < 40; round++) {
    pthread_t threads[2];
    void* error[2];
    memset(stacks, 0xa5, sizeof stacks);
    for (int i = 0; i < 2; i++) {
      pthread_attr_t attr;
      pthread_attr_init(&attr);
      if (pthread_attr_setstack(&attr, stacks[i], size)) return 1;
      if (pthread_create(&threads[i], &attr, run, stacks[i])) return 2;
      pthread_attr_destroy(&attr);
    }
    for (int i = 0; i < 2; i++) {
      if (pthread_join(threads[i], &error[i])) return 3;
      if (error[i]) return 4;
      if (used(stacks[i]) < 200 * 1024 || used(stacks[i]) > 600 * 1024) return 5;
      for (int k = size; k < size + 65536; k++)
        if (stacks[i][k] != 0xa5) return 6;
    }
    /* A smaller size keeps the top of the stack. */
    pthread_attr_t smaller;
    pthread_t third;
    pthread_attr_init(&smaller);
    if (pthread_attr_setstack(&smaller, stacks[0], size) || pthread_attr_setstacksize(&smaller, size / 2)) return 8;
    if (pthread_create(&third, &smaller, run, stacks[0] + size / 2)) return 9;
    void* third_error;
    if (pthread_join(third, &third_error) || third_error) return 10;
    /* The next thread gets a stack of its own again. */
    pthread_t plain;
    void* where;
    if (pthread_create(&plain, 0, run, stacks[0]) || pthread_join(plain, &where) || !where) return 7;
  }
  return 0;
}
