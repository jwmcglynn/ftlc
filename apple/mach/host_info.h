// MIT License, see LICENSE

#pragma once
#include <mach/mach.h>

#include "../ftlc_import.h"

#define CPU_STATE_USER 0
#define CPU_STATE_SYSTEM 1
#define CPU_STATE_IDLE 2
#define CPU_STATE_NICE 3
#define HOST_CPU_LOAD_INFO 3
#define HOST_CPU_LOAD_INFO_COUNT 4

typedef int* host_info_t;
typedef struct host_cpu_load_info { unsigned cpu_ticks[4]; } host_cpu_load_info_data_t;
