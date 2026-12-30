// The time that a thread has used on macOS.
#if defined(__APPLE__)
#include <mach/mach_init.h>
#include <mach/thread_act.h>
#include <pthread.h>

int main() {
  mach_msg_type_number_t count = THREAD_BASIC_INFO_COUNT;
  thread_basic_info_data_t info;
  mach_port_t thread = pthread_mach_thread_np(pthread_self());
  for (volatile int i = 0; i < 30000000; i = i + 1) {}
  if (thread_info(thread, THREAD_BASIC_INFO, reinterpret_cast<thread_info_t>(&info), &count)) return 1;
  if (count != sizeof(info) / sizeof(natural_t)) return 2;
  return info.user_time.seconds == 0 && info.user_time.microseconds > 0 ? 0 : 3;
}
#else
int main() {}
#endif
