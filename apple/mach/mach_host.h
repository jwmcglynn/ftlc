// MIT License, see LICENSE

#pragma once
#include <mach/host_info.h>

FTLC_IMPORT("/usr/lib/libSystem.B.dylib", "mach_host_self") unsigned ftlc_mach_host_self(void);
FTLC_IMPORT("/usr/lib/libSystem.B.dylib", "host_statistics") int ftlc_host_statistics(unsigned, int, int*, unsigned*);
#define mach_host_self ftlc_mach_host_self
#define host_statistics ftlc_host_statistics
