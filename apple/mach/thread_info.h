// MIT License, see LICENSE

#pragma once
#include <mach/mach.h>

#define THREAD_BASIC_INFO 3
#define THREAD_BASIC_INFO_COUNT ((mach_msg_type_number_t)(sizeof(thread_basic_info_data_t) / sizeof(natural_t)))

typedef unsigned thread_flavor_t;
typedef int* thread_info_t;
typedef struct thread_basic_info {
  time_value_t user_time, system_time;
  integer_t cpu_usage;
  policy_t policy;
  integer_t run_state, flags, suspend_count, sleep_time;
} thread_basic_info_data_t, *thread_basic_info_t;
