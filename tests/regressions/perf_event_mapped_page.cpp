// The page that the kernel shares with a program that reads events, and the header of each record.
#if defined(__linux__) && __has_include(<linux/perf_event.h>)
#include <linux/perf_event.h>

#include <cstddef>

int main() {
  perf_event_attr attributes{};
  attributes.type = PERF_TYPE_SOFTWARE;
  attributes.size = sizeof(attributes);
  attributes.config = PERF_COUNT_SW_CPU_CLOCK;
  attributes.sample_type = PERF_SAMPLE_IP | PERF_SAMPLE_CALLCHAIN;
  attributes.use_clockid = 1;
  perf_event_mmap_page page{};
  page.cap_user_time_zero = 1;
  if (offsetof(perf_event_mmap_page, data_head) != 1024 || page.capabilities != 1 << 5) return 1;
  perf_event_header header{PERF_RECORD_SAMPLE, 0, sizeof(perf_event_header)};
  return header.size == 8 && header.type == 9 && PERF_CONTEXT_MAX && PERF_FLAG_FD_CLOEXEC == 8 ? 0 : 2;
}
#else
int main() {}
#endif
