// The reported stack of a thread does not include the thread's variables, so a new thread has nearly all of it left.
#include <pthread.h>
thread_local char large[100000];
static void* run(void* result) {
  large[5] = 1;
  void* low = nullptr;
  unsigned long size = 0;
#if defined(__APPLE__)
  size = pthread_get_stacksize_np(pthread_self());
  low = static_cast<char*>(pthread_get_stackaddr_np(pthread_self())) - size;
#else
  pthread_attr_t attr;
  if (pthread_getattr_np(pthread_self(), &attr) || pthread_attr_getstack(&attr, &low, &size)) return nullptr;
#endif
  char* here = static_cast<char*>(__builtin_frame_address(0));
  char* high = static_cast<char*>(low) + size;
  *static_cast<int*>(result) = size < 262144 ? 2 : here <= low || here >= high ? 3 : high - here > 16384 ? 4 : 0;
  return nullptr;
}
int main() {
  int result = 1;
  pthread_attr_t attr;
  pthread_attr_init(&attr);
  pthread_attr_setstacksize(&attr, 262144);
  pthread_t thread;
  if (pthread_create(&thread, &attr, run, &result)) return 5;
  pthread_join(thread, nullptr);
  return result;
}
