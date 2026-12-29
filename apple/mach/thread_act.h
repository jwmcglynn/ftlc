// MIT License, see LICENSE

#pragma once
#include <mach/thread_info.h>

#include "../ftlc_import.h"

FTLC_IMPORT("/usr/lib/libSystem.B.dylib", "thread_info") int ftlc_thread_info(unsigned, unsigned, int*, unsigned*);
#define thread_info ftlc_thread_info
