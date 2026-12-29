// pthread_cond_timedwait must not report a timeout before the deadline on the clock of the deadline.
#include <errno.h>
#include <pthread.h>
#include <stdio.h>
#include <time.h>

static bool before(const timespec& a, const timespec& b) {
  return a.tv_sec != b.tv_sec ? a.tv_sec < b.tv_sec : a.tv_nsec < b.tv_nsec;
}

static int check(clockid_t clock, pthread_cond_t* c, pthread_mutex_t* m) {
  for (int i = 0; i < 3000; i++) {
    timespec end, now;
    clock_gettime(clock, &end);
    end.tv_nsec += i % 30 ? 1000 + i * 7 : 1000000;
    if (end.tv_nsec >= 1000000000) end.tv_nsec -= 1000000000, end.tv_sec++;
    int r;
    while ((r = pthread_cond_timedwait(c, m, &end)) == 0) {}
    clock_gettime(clock, &now);
    if (r != ETIMEDOUT) return printf("clock %d: error %d\n", (int)clock, r), 1;
    if (before(now, end)) return printf("clock %d: timeout before the deadline in round %d\n", (int)clock, i), 1;
  }
  return 0;
}

int main() {
  pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
  pthread_cond_t real = PTHREAD_COND_INITIALIZER;
  pthread_mutex_lock(&m);
  if (check(CLOCK_REALTIME, &real, &m)) return 1;
#if defined(__linux__) || (defined(__APPLE__) && defined(__FTLC__))
  pthread_condattr_t a;
  pthread_condattr_init(&a);
  pthread_condattr_setclock(&a, CLOCK_MONOTONIC);
  pthread_cond_t monotonic;
  pthread_cond_init(&monotonic, &a);
  if (check(CLOCK_MONOTONIC, &monotonic, &m)) return 1;
#endif
  pthread_mutex_unlock(&m);
}
