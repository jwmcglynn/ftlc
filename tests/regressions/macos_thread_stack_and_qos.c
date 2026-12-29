/* The stack bounds and quality-of-service calls that Apple's <pthread.h> declares. */
#if defined(__APPLE__)
#include <pthread.h>
#include <pthread/qos.h>
static void* on_thread(void* result) {
  char here;
  char* top = (char*)pthread_get_stackaddr_np(pthread_self());
  size_t size = pthread_get_stacksize_np(pthread_self());
  qos_class_t qos = QOS_CLASS_UTILITY;
  *(int*)result = size >= 1 << 19 && size <= 1 << 21 && &here < top && &here > top - size ? pthread_set_qos_class_self_np(qos, 0) : 2;
  if (!*(int*)result && qos_class_self() != qos) *(int*)result = 5;
  return 0;
}
int main(void) {
  char here;
  char* top = (char*)pthread_get_stackaddr_np(pthread_self());
  if (&here >= top || &here <= top - pthread_get_stacksize_np(pthread_self())) return 1;
  int result = 3;
  pthread_attr_t attr;
  pthread_t thread;
  pthread_attr_init(&attr);
  pthread_attr_setstacksize(&attr, 1 << 20);
  if (pthread_create(&thread, &attr, on_thread, &result)) return 4;
  pthread_join(thread, 0);
  return result;
}
#else
int main(void) { return 0; }
#endif
